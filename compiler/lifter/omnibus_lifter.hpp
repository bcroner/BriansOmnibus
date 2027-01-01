#pragma once
// Guest machine code (x86-64 or ARM64) -> RV64.
//
// The guest image keeps its bytes and addresses; translated code is placed next to it. Discovery
// follows control flow from the given roots, so data in the text section is not misread as code.
//   * Guest registers live in host registers (see each front end). `gp` points at a GuestContext.
//   * Guest flags are written only when a later instruction can read them. With the X-Omnibus
//     extension that is one instruction; without it, a short sequence keeps them in x27.
//   * A guest call pushes its real return address, but returns through the host stack.
//   * An instruction that is not supported is reported in `problems` and becomes EBREAK. It is
//     never skipped.
#include "binary_loader.hpp"
#include "rv64_asm.hpp"
#include <cstddef>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>

namespace omnibus::compiler {

struct GuestContext {
    uint64_t gpr[32];          // x86: rax rcx rdx rbx rsp rbp rsi rdi r8-r15;  ARM: x0-x30, [31] = sp
    uint8_t  vreg[32][32];     // x86: ymm0-15;  ARM: v0-v31, low 16 bytes
};
static_assert(sizeof(GuestContext) == 256 + 1024);

enum class MemoryModel : uint8_t {
    HardwareTso,               // x86 only: set CSR 0x800 on entry, clear it on exit
    Fences,                    // x86 only: order loads and stores with FENCE on a weakly ordered machine
    Relaxed                    // no ordering added (single-threaded x86 guests; always right for ARM)
};

struct LiftOptions {
    bool        hardware_flags = true;    // use custom-0 and CSR 0x801
    MemoryModel memory = MemoryModel::HardwareTso;
    bool        fuse_branches = true;     // compare + conditional branch -> one RISC-V branch
    uint64_t    code_address = 0;         // where translated code will run
    static LiftOptions portable() { return {false, MemoryModel::Fences, true, 0}; }
};

struct Translation {
    std::vector<uint32_t>        code;            // code[0] is enter(GuestContext *ctx, void *entry)
    std::map<uint64_t, uint64_t> entry;           // guest address -> host address, for each root
    std::vector<std::string>     problems;
    std::vector<uint64_t>        indirect_jumps;  // jump-table or tail-call jumps whose targets are only known at run time
    size_t                       guest_instructions = 0;
    bool                         uses_vectors = false;
    bool                         uses_float = false;
    bool                         uses_indirect = false;   // calls or jumps through a register
};

enum FlagBits : uint8_t { fS = 1, fZ = 2, fC = 4, fO = 8, fP = 16, fAll = 31 };
enum class Flow : uint8_t { Next, Jump, Cond, Call, Ret, JumpReg, CallReg, Stop };

struct InsnInfo {
    virtual ~InsnInfo() = default;
    uint64_t pc = 0, target = 0;
    unsigned len = 0;
    Flow     flow = Flow::Next;
    uint8_t  use = 0, def = 0;     // guest flags read / fully overwritten
};

class FrontEnd {
public:
    struct Guest { uint64_t base; std::span<const uint8_t> bytes; uint64_t text_lo, text_hi; };

    FrontEnd(const Guest& g, const LiftOptions& o) : g_(g), opt_(o) {}
    virtual ~FrontEnd() = default;

    Translation run(const std::vector<uint64_t>& roots) {
        discover(roots);
        flag_liveness();
        emit_enter();
        for (auto& [pc, ii] : insns_) label_[pc] = a_.new_label();
        uint64_t expect = 0;
        bool falls = false;
        const InsnInfo* prev = nullptr;
        for (auto it = insns_.begin(); it != insns_.end(); ++it) {
            auto& [pc, ii] = *it;
            if (falls && expect != pc) { a_.j(target_label(expect)); falls = false; }
            a_.bind(label_[pc]);
            if (leaders_.count(pc) || !prev) vcfg_ = {0, 0};
            if (skip_) { skip_ = false; }
            else {
                auto nx = std::next(it);
                bool can = opt_.fuse_branches && nx != insns_.end() && nx->first == pc + ii->len &&
                           nx->second->flow == Flow::Cond && !leaders_.count(nx->first) && live_out_[nx->first] == 0;
                skip_ = can && emit_fused(*ii, *nx->second);
                if (!skip_) emit(*ii, live_out_[pc]);
            }
            prev = ii.get();
            expect = pc + ii->len;
            falls = ii->flow == Flow::Next || ii->flow == Flow::Cond || ii->flow == Flow::Call || ii->flow == Flow::CallReg;
        }
        if (falls) a_.j(target_label(expect));
        emit_dispatch();
        for (auto& [pc, l] : stubs_) { a_.bind(l); a_.li(T0, pc); a_.ebreak(); }
        auto out = a_.finish();
        Translation t;
        t.code = std::move(out.code);
        for (uint64_t r : roots)
            if (label_.count(r)) t.entry[r] = opt_.code_address + static_cast<uint64_t>(out.label_offset[static_cast<size_t>(label_[r])]);
        if (dispatch_used_) append_map(t, out.label_offset);
        t.problems = std::move(problems_);
        for (auto& [pc, ii] : insns_) if (ii->flow == Flow::JumpReg) t.indirect_jumps.push_back(pc);
        t.guest_instructions = insns_.size();
        t.uses_vectors = vec_; t.uses_float = fp_; t.uses_indirect = dispatch_used_;
        return t;
    }

protected:
    Guest       g_;
    LiftOptions opt_;
    Rv64Asm     a_;
    bool        vec_ = false, fp_ = false;
    std::vector<std::string> problems_;

    virtual std::unique_ptr<InsnInfo> decode(uint64_t pc) = 0;
    virtual void emit(const InsnInfo&, uint8_t live) = 0;
    virtual bool emit_fused(const InsnInfo& cmp, const InsnInfo& br) = 0;
    virtual void load_guest_state() = 0;
    virtual void save_guest_state() = 0;

    uint64_t fetch(uint64_t pc, unsigned n) const {
        if (pc < g_.base || pc - g_.base > g_.bytes.size() || n > g_.bytes.size() - (pc - g_.base))
            throw std::runtime_error("instruction fetch outside the image");
        uint64_t v = 0;
        for (unsigned k = 0; k < n; ++k) v |= static_cast<uint64_t>(g_.bytes[pc - g_.base + k]) << (8 * k);
        return v;
    }
    [[nodiscard]] bool in_text(uint64_t a) const { return a >= g_.text_lo && a < g_.text_hi; }
    void note_code_pointer(uint64_t a) { if (in_text(a)) pending_.push_back(a); }

    void problem(uint64_t pc, const std::string& what) {
        std::ostringstream s;
        s << "0x" << std::hex << pc << ": " << what;
        problems_.push_back(s.str());
        a_.ebreak();
    }
    Rv64Asm::Label target_label(uint64_t pc) {
        if (auto it = label_.find(pc); it != label_.end()) return it->second;
        auto [it, fresh] = stubs_.try_emplace(pc, 0);
        if (fresh) {
            it->second = a_.new_label();
            std::ostringstream s; s << "0x" << std::hex << pc << ": jump target outside the translated code";
            problems_.push_back(s.str());
        }
        return it->second;
    }

    // ---- calls: host return addresses stay on the host stack
    void host_call(Rv64Asm::Label l) {
        a_.addi(SP, SP, -16); a_.sd(RA, SP, 0);
        a_.jal(RA, l);
        a_.ld(RA, SP, 0); a_.addi(SP, SP, 16);
        vcfg_ = {0, 0};
    }
    void host_ret() { a_.jalr(X0, RA); }
    // guest target address in T0
    void call_dispatch() { dispatch_used_ = true; ensure_dispatch(); host_call(dispatch_); }
    void jump_dispatch() { dispatch_used_ = true; ensure_dispatch(); a_.j(dispatch_); }

    // ---- flags
    void write_flags(int reg) { if (opt_.hardware_flags) a_.csrw(0x801, reg); else a_.mv(FLAGS, reg); }
    // -> register holding the packed flags
    int read_flags(int scratch) {
        if (!opt_.hardware_flags) return FLAGS;
        a_.csrr(scratch, 0x801);
        return scratch;
    }
    // d = d | (bit << n), bit already 0/1 in t
    void put_flag(int d, int t, int n) { if (n) a_.slli(t, t, n); a_.or_(d, d, t); }
    // S, Z, P of `r` (zero-extended, `bytes` wide) into d; uses t
    void szp(int d, int r, int bytes, uint8_t live, int t) {
        a_.mv(d, X0);
        if (live & fS) { a_.srli(d, r, 8 * bytes - 1); if (bytes < 8) a_.andi(d, d, 1); }
        if (live & fZ) { a_.seqz(t, r); put_flag(d, t, 1); }
        if (live & fP) {
            int q = t == T6 ? T5 : T6;
            a_.srli(q, r, 4); a_.xor_(t, r, q); a_.srli(q, t, 2); a_.xor_(t, t, q);
            a_.srli(q, t, 1); a_.xor_(t, t, q); a_.not_(t, t); a_.andi(t, t, 1); put_flag(d, t, 4);
        }
    }

    enum AluOp : uint8_t { ADD = 0, SUB = 1, AND = 2, OR = 3, XOR = 4 };
    // d = x op y (zero-extended to `bytes`), setting the flags in `live`.
    // `other_live`: set for instructions that must leave the guest flags alone while they are live.
    // d may be X0, x or y. Uses T3..T6; x and y must not be among them.
    void alu(AluOp op, int bytes, int d, int x, int y, uint8_t live, bool carry_in = false, bool arm = false, bool keep_c = false, bool other_live = false) {
        uint32_t size = bytes == 8 ? 0 : bytes == 4 ? 1 : bytes == 2 ? 2 : 3;
        if (opt_.hardware_flags && (live || carry_in || (!other_live && bytes != 8))) {
            a_.xop(op, size | (carry_in ? 4u : 0u) | (arm ? 8u : 0u) | (keep_c ? 16u : 0u), d, x, y);
            return;
        }
        auto plain = [&](int dd, int p, int q) {
            switch (op) {
                case ADD: a_.add(dd, p, q); break;
                case SUB: a_.sub(dd, p, q); break;
                case AND: a_.and_(dd, p, q); break;
                case OR:  a_.or_(dd, p, q); break;
                case XOR: a_.xor_(dd, p, q); break;
            }
        };
        if (!live && !carry_in) {
            if (d == X0) return;
            plain(d, x, y); a_.zext(d, d, bytes);
            return;
        }
        bool arith = op == ADD || op == SUB;
        int p = x, q = y;
        if (bytes != 8) { a_.zext(T3, x, bytes); a_.zext(T4, y, bytes); p = T3; q = T4; }
        // T5 = result, T6 = carry / borrow out
        if (!arith) { plain(T5, p, q); }
        else if (!carry_in) {
            plain(T5, p, q);
            if (live & fC) { if (bytes == 8) { if (op == ADD) a_.sltu(T6, T5, p); else a_.sltu(T6, p, q); } else { a_.srli(T6, T5, 8 * bytes); a_.andi(T6, T6, 1); } }
        } else {
            a_.srli(T6, FLAGS, 2); a_.andi(T6, T6, 1);
            if (arm && op == SUB) a_.xori(T6, T6, 1);
            if (bytes != 8) { plain(T5, p, q); plain(T5, T5, T6); a_.srli(T6, T5, 8 * bytes); a_.andi(T6, T6, 1); }
            else {                                                        // two-step 64-bit carry
                if (op == ADD) { a_.add(T5, p, T6); a_.sltu(T6, T5, T6); a_.add(T5, T5, q); a_.sltu(T3, T5, q); a_.or_(T6, T6, T3); }
                else { a_.sub(T5, p, q); a_.sltu(T3, p, q); a_.sltu(T4, T5, T6); a_.sub(T5, T5, T6); a_.or_(T6, T3, T4); }
            }
        }
        if (bytes != 8) a_.zext(T5, T5, bytes);
        if (live) {
            // OF needs p, q and the result; T4 and FLAGS are scratch from here on
            int f = T6;                                                   // starts as the carry bit
            if (!arith || !(live & fC)) a_.mv(f, X0);
            else if (arm && op == SUB) a_.xori(f, f, 1);
            if (keep_c) { a_.srli(f, FLAGS, 2); a_.andi(f, f, 1); }
            a_.slli(f, f, 2);
            if (arith && (live & fO)) {
                // sign of (p ^ r) & (op == ADD ? q ^ r : p ^ q)
                a_.xor_(FLAGS, p, T5);
                if (op == ADD) a_.xor_(T4, q, T5); else a_.xor_(T4, p, q);
                a_.and_(T4, T4, FLAGS);
                a_.srli(T4, T4, 8 * bytes - 1); if (bytes < 8) a_.andi(T4, T4, 1);
                a_.slli(T4, T4, 3); a_.or_(f, f, T4);
            }
            if (live & fS) { a_.srli(T4, T5, 8 * bytes - 1); a_.or_(f, f, T4); }
            if (live & fZ) { a_.seqz(T4, T5); a_.slli(T4, T4, 1); a_.or_(f, f, T4); }
            if (live & fP) {
                a_.srli(T4, T5, 4); a_.xor_(T4, T4, T5); a_.srli(FLAGS, T4, 2); a_.xor_(T4, T4, FLAGS);
                a_.srli(FLAGS, T4, 1); a_.xor_(T4, T4, FLAGS); a_.not_(T4, T4); a_.andi(T4, T4, 1); a_.slli(T4, T4, 4); a_.or_(f, f, T4);
            }
            a_.mv(FLAGS, f);
        }
        if (d != X0) a_.mv(d, T5);
    }

    // d = 1 if the condition holds. cc: x86 encoding 0..15, or 16 + ARM condition. Uses T5, T6.
    void setcc(int d, int cc) {
        if (opt_.hardware_flags) { a_.xsetcc(d, cc); return; }
        int f = FLAGS;
        auto bit = [&](int n) { if (n) a_.srli(d, f, n); if (n != 4) a_.andi(d, n ? d : f, 1); };
        auto s_ne_o = [&](int r) { a_.srli(r, f, 3); a_.xor_(r, r, f); a_.andi(r, r, 1); };
        bool inv = cc & 1;
        if (cc < 16) {
            switch (cc >> 1) {
                case 0: bit(3); break;
                case 1: bit(2); break;
                case 2: bit(1); break;
                case 3: a_.andi(d, f, fC | fZ); a_.snez(d, d); break;
                case 4: bit(0); break;
                case 5: bit(4); break;
                case 6: s_ne_o(d); break;
                default: s_ne_o(T6); a_.srli(d, f, 1); a_.or_(d, d, T6); a_.andi(d, d, 1); break;
            }
        } else {
            switch ((cc >> 1) & 7) {
                case 0: bit(1); break;
                case 1: bit(2); break;
                case 2: bit(0); break;
                case 3: bit(3); break;
                case 4: a_.andi(d, f, fC | fZ); a_.addi(d, d, -fC); a_.seqz(d, d); break;      // C && !Z
                case 5: s_ne_o(d); inv = !inv; break;
                case 6: s_ne_o(T6); a_.srli(d, f, 1); a_.or_(d, d, T6); a_.andi(d, d, 1); inv = !inv; break;
                default: a_.li(d, 1); inv = false; break;
            }
        }
        if (inv) a_.xori(d, d, 1);
    }

    // ---- bit counting without Zbb. In and out in d; uses T5, T6.
    void popcount(int d) {
        a_.li(T6, 0x5555555555555555ull); a_.srli(T5, d, 1); a_.and_(T5, T5, T6); a_.sub(d, d, T5);
        a_.li(T6, 0x3333333333333333ull); a_.srli(T5, d, 2); a_.and_(T5, T5, T6); a_.and_(d, d, T6); a_.add(d, d, T5);
        a_.li(T6, 0x0F0F0F0F0F0F0F0Full); a_.srli(T5, d, 4); a_.add(d, d, T5); a_.and_(d, d, T6);
        a_.li(T6, 0x0101010101010101ull); a_.mul(d, d, T6); a_.srli(d, d, 56);
    }
    void count_trailing(int d) { a_.addi(T5, d, -1); a_.not_(d, d); a_.and_(d, d, T5); popcount(d); }      // 64 for 0
    void count_leading(int d) {                                                                            // 64 for 0
        for (int s : {1, 2, 4, 8, 16, 32}) { a_.srli(T5, d, s); a_.or_(d, d, T5); }
        a_.not_(d, d); popcount(d);
    }
    void swap_groups(int d, uint64_t mask, int n) {
        a_.li(T6, mask); a_.srli(T5, d, n); a_.and_(T5, T5, T6); a_.and_(d, d, T6); a_.slli(d, d, n); a_.or_(d, d, T5);
    }
    void byteswap64(int d) {
        swap_groups(d, 0x00FF00FF00FF00FFull, 8); swap_groups(d, 0x0000FFFF0000FFFFull, 16);
        a_.srli(T5, d, 32); a_.slli(d, d, 32); a_.or_(d, d, T5);
    }
    void bitreverse64(int d) {
        swap_groups(d, 0x5555555555555555ull, 1); swap_groups(d, 0x3333333333333333ull, 2);
        swap_groups(d, 0x0F0F0F0F0F0F0F0Full, 4); byteswap64(d);
    }

    // ---- vector configuration, tracked so that repeated VSETVLI are dropped
    void vcfg(unsigned bytes, unsigned sew) {
        vec_ = true;
        if (vcfg_.first == bytes && vcfg_.second == sew) return;
        unsigned n = bytes * 8 / sew;
        if (n < 32) a_.vsetivli(n, sew); else { a_.li(T6, n); a_.vsetvli_x(T6, sew); }
        vcfg_ = {bytes, sew};
    }
    void vcfg_reset() { vcfg_ = {0, 0}; }

private:
    std::map<uint64_t, std::unique_ptr<InsnInfo>> insns_;
    std::set<uint64_t>                 leaders_;
    std::map<uint64_t, uint8_t>        live_out_;
    std::map<uint64_t, Rv64Asm::Label> label_, stubs_;
    std::vector<uint64_t>              pending_;
    std::pair<unsigned, unsigned>      vcfg_{0, 0};
    Rv64Asm::Label                     dispatch_ = -1, literal_ = -1;
    bool                               dispatch_used_ = false, skip_ = false;

    void discover(const std::vector<uint64_t>& roots) {
        pending_.assign(roots.begin(), roots.end());
        while (!pending_.empty()) {
            uint64_t pc = pending_.back();
            pending_.pop_back();
            leaders_.insert(pc);
            while (in_text(pc) && !insns_.count(pc)) {
                auto ii = decode(pc);
                ii->pc = pc;
                const InsnInfo& r = *ii;
                insns_[pc] = std::move(ii);
                if (r.flow == Flow::Jump || r.flow == Flow::Cond || r.flow == Flow::Call) pending_.push_back(r.target);
                pc += r.len;
                if (r.flow == Flow::Cond || r.flow == Flow::Call || r.flow == Flow::CallReg) leaders_.insert(pc);
                if (r.flow == Flow::Jump || r.flow == Flow::Ret || r.flow == Flow::JumpReg || r.flow == Flow::Stop) break;
            }
        }
    }

    // Flags are not live across calls and returns (true of the Windows, SysV and AAPCS64 ABIs).
    void flag_liveness() {
        std::map<uint64_t, uint8_t> in;
        auto get = [&](uint64_t pc) { auto it = in.find(pc); return it == in.end() ? uint8_t{0} : it->second; };
        for (bool changed = true; changed;) {
            changed = false;
            for (auto it = insns_.rbegin(); it != insns_.rend(); ++it) {
                const InsnInfo& r = *it->second;
                uint8_t out = 0;
                if (r.flow == Flow::Next || r.flow == Flow::Cond) out |= get(it->first + r.len);
                if (r.flow == Flow::Cond || r.flow == Flow::Jump) out |= get(r.target);
                uint8_t v = static_cast<uint8_t>(r.use | (out & ~r.def));
                live_out_[it->first] = out;
                if (v != get(it->first)) { in[it->first] = v; changed = true; }
            }
        }
    }

    void emit_enter() {
        // enter(ctx = a0, entry = a1), standard RISC-V calling convention
        static constexpr int saved[] = {RA, GP, 8, 9, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27};
        a_.addi(SP, SP, -112);
        for (int k = 0; k < 14; ++k) a_.sd(saved[k], SP, 8 * k);
        a_.mv(GP, 10);
        a_.mv(T0, 11);
        if (!opt_.hardware_flags) a_.mv(FLAGS, X0);
        if (opt_.memory == MemoryModel::HardwareTso) a_.csrwi(0x800, tso_guest() ? 1 : 0);
        load_guest_state();
        a_.jalr(RA, T0);
        save_guest_state();
        if (opt_.memory == MemoryModel::HardwareTso && tso_guest()) a_.csrwi(0x800, 0);
        for (int k = 0; k < 14; ++k) a_.ld(saved[k], SP, 8 * k);
        a_.addi(SP, SP, 112);
        a_.jalr(X0, RA);
    }
    virtual bool tso_guest() const = 0;
    virtual unsigned insn_align() const = 0;

    void ensure_dispatch() { if (dispatch_ < 0) { dispatch_ = a_.new_label(); literal_ = a_.new_label(); } }
    // T0 = guest address -> jump to its translation, or stop if there is none.
    // A table after the code holds one offset per possible instruction address; the two literal
    // words locate the table and the start of the code relative to themselves.
    void emit_dispatch() {
        if (!dispatch_used_) return;
        auto bad = a_.new_label(), after = a_.new_label();
        a_.bind(dispatch_);
        a_.li(T5, g_.text_lo); a_.sub(T5, T0, T5);
        a_.li(T6, g_.text_hi - g_.text_lo);
        a_.branch(7, T5, T6, bad);                               // bgeu
        if (insn_align() == 1) a_.slli(T5, T5, 2);
        a_.jal(T4, after);
        a_.bind(literal_); a_.word(0); a_.word(0);
        a_.bind(after);
        a_.load(T6, T4, 0, 4, false); a_.add(T6, T6, T4); a_.add(T5, T5, T6);
        a_.load(T5, T5, 0, 4, false); a_.beqz(T5, bad);
        a_.load(T6, T4, 4, 4, false); a_.sub(T6, T4, T6); a_.add(T5, T5, T6);
        a_.jalr(X0, T5);
        a_.bind(bad); a_.ebreak();
    }
    void append_map(Translation& t, const std::vector<int64_t>& off) {
        size_t lit = static_cast<size_t>(off[static_cast<size_t>(literal_)]) / 4, table = t.code.size();
        t.code[lit] = static_cast<uint32_t>((table - lit) * 4);
        t.code[lit + 1] = static_cast<uint32_t>(lit * 4);
        t.code.resize(table + (g_.text_hi - g_.text_lo + insn_align() - 1) / insn_align(), 0);
        for (auto& [pc, l] : label_)
            if (in_text(pc)) t.code[table + (pc - g_.text_lo) / insn_align()] = static_cast<uint32_t>(off[static_cast<size_t>(l)]);
    }
};

} // namespace omnibus::compiler
