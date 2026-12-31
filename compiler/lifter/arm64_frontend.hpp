#pragma once
// ARM64 front end: the A64 base integer ISA, LSE and exclusive atomics, scalar FP and common NEON.
//   x0-x7 -> x10-x17, x8-x11 -> x18-x21, x19-x23 -> x22-x26, sp -> x8, x29 -> x9.
//   The other registers live in the GuestContext and are loaded and stored around each use.
//   v0-v11 -> v4-v15, v16-v31 -> v16-v31; v12-v15 are not supported; v0-v3 scratch.
#include "omnibus_lifter.hpp"

namespace omnibus::compiler {

class Arm64FrontEnd final : public FrontEnd {
public:
    using FrontEnd::FrontEnd;

private:
    struct Insn final : InsnInfo { uint32_t w = 0; };
    static constexpr int kGpr[32] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, -1, -1, -1, -1,
                                     -1, -1, -1, 22, 23, 24, 25, 26, -1, -1, -1, -1, -1, 9, -1, 8};
    static constexpr int kSp = 31, kZr = 32;       // register numbers as used below: 31 = SP, 32 = XZR
    static int vr(int n) { return n < 12 ? n + 4 : n; }
    static bool vbad(int n) { return n >= 12 && n < 16; }

    static uint32_t bits(uint32_t w, int hi, int lo) { return w >> lo & ((1u << (hi - lo + 1)) - 1); }
    static int64_t  sx(uint64_t v, int n) { return static_cast<int64_t>(v << (64 - n)) >> (64 - n); }

    bool simd_ = false;
    std::map<int, uint64_t> page_;                 // ADRP results still known in the current straight-line run

    bool tso_guest() const override { return false; }
    unsigned insn_align() const override { return 4; }
    void load_guest_state() override {
        for (int k = 0; k < 32; ++k) if (kGpr[k] >= 0) a_.ld(kGpr[k], GP, 8 * k);
        if (!simd_) return;
        vec_ = true;
        a_.vsetivli(16, 8);
        for (int k = 0; k < 32; ++k) if (!vbad(k)) { a_.addi(T6, GP, 256 + 32 * k); a_.vload(vr(k), T6, 8); }
    }
    void save_guest_state() override {
        for (int k = 0; k < 32; ++k) if (kGpr[k] >= 0) a_.sd(kGpr[k], GP, 8 * k);
        if (!simd_) return;
        a_.vsetivli(16, 8);
        for (int k = 0; k < 32; ++k) if (!vbad(k)) { a_.addi(T6, GP, 256 + 32 * k); a_.vstore(vr(k), T6, 8); }
    }

    std::unique_ptr<InsnInfo> decode(uint64_t pc) override {
        auto up = std::make_unique<Insn>();
        Insn& d = *up;
        d.pc = pc; d.len = 4;
        uint32_t w = d.w = static_cast<uint32_t>(fetch(pc, 4));
        auto cc_use = [](uint32_t c) -> uint8_t {
            static constexpr uint8_t t[8] = {fZ, fC, fS, fO, fC | fZ, fS | fO, fS | fO | fZ, 0};
            return t[c >> 1 & 7];
        };
        if ((w & 0x7C000000) == 0x14000000) {
            d.flow = (w >> 31) ? Flow::Call : Flow::Jump;
            d.target = pc + static_cast<uint64_t>(sx(w & 0x3FFFFFF, 26) * 4);
        } else if ((w & 0xFF000010) == 0x54000000) {
            d.flow = Flow::Cond; d.target = pc + static_cast<uint64_t>(sx(bits(w, 23, 5), 19) * 4); d.use = cc_use(w & 15);
        } else if ((w & 0x7E000000) == 0x34000000) {
            d.flow = Flow::Cond; d.target = pc + static_cast<uint64_t>(sx(bits(w, 23, 5), 19) * 4);
        } else if ((w & 0x7E000000) == 0x36000000) {
            d.flow = Flow::Cond; d.target = pc + static_cast<uint64_t>(sx(bits(w, 18, 5), 14) * 4);
        } else if ((w & 0xFFFFFC1F) == 0xD65F0000) d.flow = Flow::Ret;
        else if ((w & 0xFFFFFC1F) == 0xD61F0000) d.flow = Flow::JumpReg;
        else if ((w & 0xFFFFFC1F) == 0xD63F0000) d.flow = Flow::CallReg;
        else if ((w & 0xFFE0001F) == 0xD4200000) d.flow = Flow::Stop;                       // BRK
        else if ((w & 0x1F000000) == 0x11000000 || (w & 0x1F000000) == 0x0B000000) { if (w >> 29 & 1) d.def = fAll; }
        else if ((w & 0x7F800000) == 0x72000000 || (w & 0x7F000000) == 0x6A000000) d.def = fAll;
        else if ((w & 0x1FE0FC00) == 0x1A000000) { d.use = fC; if (w >> 29 & 1) d.def = fAll; }
        else if ((w & 0x3FE00000) == 0x3A400000) { d.use = cc_use(bits(w, 15, 12)); d.def = fAll; }   // CCMP, CCMN
        else if ((w & 0x3FE00800) == 0x1A800000) d.use = cc_use(bits(w, 15, 12));           // CSEL family
        else if ((w & 0xFF20FC07) == 0x1E202000) d.def = fAll;                              // FCMP
        else if ((w & 0xFF200C00) == 0x1E200C00) d.use = cc_use(bits(w, 15, 12));           // FCSEL
        if ((w & 0x0E000000) == 0x0E000000 || ((w & 0x3A000000) == 0x28000000 && (w >> 26 & 1)) || ((w & 0x0A000000) == 0x08000000 && (w >> 26 & 1))) simd_ = true;
        // ADRP + ADD that lands in the code is a function pointer
        if ((w & 0x9F000000) == 0x90000000)
            page_[w & 31] = (pc & ~0xFFFull) + static_cast<uint64_t>(sx(bits(w, 23, 5) << 2 | bits(w, 30, 29), 21)) * 4096;
        else if ((w & 0xFFC00000) == 0x91000000) { auto it = page_.find(bits(w, 9, 5)); if (it != page_.end()) note_code_pointer(it->second + bits(w, 21, 10)); }
        else if ((w & 0x9F000000) == 0x10000000) note_code_pointer(pc + static_cast<uint64_t>(sx(bits(w, 23, 5) << 2 | bits(w, 30, 29), 21)));
        if (d.flow != Flow::Next) page_.clear();
        return up;
    }

    // ------------------------------------------------------------------ registers
    int get(int r, int t) {
        if (r == kZr) return X0;
        if (kGpr[r] >= 0) return kGpr[r];
        a_.ld(t, GP, 8 * r);
        return t;
    }
    // where to compute a result for r, and what to do afterwards
    int dst(int r, int t) const { return r != kZr && kGpr[r] >= 0 ? kGpr[r] : t; }
    void put(int r, int v) {
        if (r == kZr) return;
        if (kGpr[r] >= 0) a_.mv(kGpr[r], v); else a_.sd(v, GP, 8 * r);
    }
    static int zr(uint32_t r) { return r == 31 ? kZr : static_cast<int>(r); }
    static int spr(uint32_t r) { return static_cast<int>(r); }

    void unsupported(const Insn& d) {
        std::ostringstream s; s << "unsupported ARM64 instruction: " << std::hex << d.w;
        problem(d.pc, s.str());
    }

    // d = value of register r shifted; zero-extended for 32-bit
    int shifted(int r, uint32_t type, int amt, int n, int t) {
        int x = get(r, t);
        if (amt == 0) return x;
        switch (type) {
            case 0: a_.slli(t, x, amt); break;
            case 1: if (n == 4) { a_.zext(t, x, 4); x = t; } a_.srli(t, x, amt); break;
            case 2: if (n == 4) { a_.sext(t, x, 4); x = t; } a_.srai(t, x, amt); break;
            default: ror_imm(t, x, amt, n); break;
        }
        return t;
    }
    void ror_imm(int d, int x, int amt, int n) {
        if (n == 4) { a_.zext(T5, x, 4); a_.srli(T6, T5, amt); a_.slli(T5, T5, 32 - amt); a_.or_(d, T5, T6); a_.zext(d, d, 4); }
        else { a_.srli(T6, x, amt); a_.slli(T5, x, 64 - amt); a_.or_(d, T5, T6); }
    }
    static bool logic_imm(uint32_t w, int n, uint64_t& out) {
        uint32_t N = w >> 22 & 1, immr = bits(w, 21, 16), imms = bits(w, 15, 10);
        uint32_t v = N << 6 | (~imms & 63);
        int len = -1;
        for (int k = 6; k >= 0; --k) if (v >> k & 1) { len = k; break; }
        if (len < 1 || (n == 4 && N)) return false;
        uint32_t size = 1u << len, S = imms & (size - 1), R = immr & (size - 1);
        if (S == size - 1) return false;
        uint64_t e = (1ull << (S + 1)) - 1, mask = size == 64 ? ~0ull : (1ull << size) - 1;
        if (R) e = (e >> R | e << (size - R)) & mask;
        out = 0;
        for (uint32_t k = 0; k < 64; k += size) out |= e << k;
        if (n == 4) out &= 0xFFFFFFFF;
        return true;
    }

    // ------------------------------------------------------------------ compare + branch
    bool emit_fused(const InsnInfo& ci, const InsnInfo& bi) override {
        uint32_t w = static_cast<const Insn&>(ci).w, b = static_cast<const Insn&>(bi).w;
        if ((b & 0xFF000010) != 0x54000000) return false;
        int cc = b & 15, n = (w >> 31) ? 8 : 4;
        if (cc == 4 || cc == 5 || cc == 6 || cc == 7 || cc >= 14) return false;
        int x, y;
        if ((w & 0x7F00001F) == 0x7100001F) {                                               // CMP imm
            uint64_t imm = static_cast<uint64_t>(bits(w, 21, 10)) << ((w >> 22 & 1) ? 12 : 0);
            x = get(spr(bits(w, 9, 5)), T1); y = X0;
            if (n == 4) { a_.sext(T1, x, 4); x = T1; }
            if (imm) { a_.li(T2, imm); y = T2; }
        } else if ((w & 0x7F20001F) == 0x6B00001F && bits(w, 15, 10) == 0) {                // CMP reg
            x = get(zr(bits(w, 9, 5)), T1); y = get(zr(bits(w, 20, 16)), T2);
            if (n == 4) { a_.sext(T1, x, 4); a_.sext(T2, y, 4); x = T1; y = T2; }
        } else return false;
        auto l = target_label(bi.target);
        switch (cc) {
            case 0:  a_.branch(0, x, y, l); break;
            case 1:  a_.branch(1, x, y, l); break;
            case 2:  a_.branch(7, x, y, l); break;
            case 3:  a_.branch(6, x, y, l); break;
            case 8:  a_.branch(6, y, x, l); break;
            case 9:  a_.branch(7, y, x, l); break;
            case 10: a_.branch(5, x, y, l); break;
            case 11: a_.branch(4, x, y, l); break;
            case 12: a_.branch(4, y, x, l); break;
            default: a_.branch(5, y, x, l); break;
        }
        return true;
    }

    // ------------------------------------------------------------------ main dispatch
    void emit(const InsnInfo& ii, uint8_t live) override {
        const auto& d = static_cast<const Insn&>(ii);
        size_t before = problems_.size();
        if (!(control(d) || data_imm(d, live) || data_reg(d, live) || memory(d) || fp_simd(d, live)) && problems_.size() == before) unsupported(d);
    }

    bool control(const Insn& d) {
        uint32_t w = d.w;
        switch (d.flow) {
            case Flow::Jump: a_.j(target_label(d.target)); return true;
            case Flow::Call: a_.li(T1, d.pc + 4); put(30, T1); host_call(target_label(d.target)); return true;
            case Flow::Ret: if (bits(w, 9, 5) != 30) return false; host_ret(); return true;
            case Flow::JumpReg: a_.mv(T0, get(static_cast<int>(bits(w, 9, 5)), T0)); jump_dispatch(); return true;
            case Flow::CallReg: a_.mv(T0, get(static_cast<int>(bits(w, 9, 5)), T0)); a_.li(T1, d.pc + 4); put(30, T1); call_dispatch(); return true;
            case Flow::Stop: a_.ebreak(); return true;
            case Flow::Cond: {
                auto l = target_label(d.target);
                if ((w & 0xFF000000) == 0x54000000) { setcc(T1, 16 + static_cast<int>(w & 15)); a_.bnez(T1, l); return true; }
                int x = get(zr(w & 31), T1);
                if ((w & 0x7E000000) == 0x34000000) { if (!(w >> 31)) { a_.sext(T1, x, 4); x = T1; } }
                else {
                    int bit = static_cast<int>(bits(w, 23, 19) | (w >> 31) << 5);
                    a_.srli(T1, x, bit); a_.andi(T1, T1, 1); x = T1;
                }
                if (w >> 24 & 1) a_.bnez(x, l); else a_.beqz(x, l);
                return true;
            }
            default: break;
        }
        if ((w & 0xFFFFF01F) == 0xD503201F) return true;                                    // NOP and other hints (BTI, PACIASP, YIELD)
        if ((w & 0xFFFFF000) == 0xD5033000) { a_.fence(15, 15); return true; }              // DMB, DSB, ISB, CLREX
        return false;
    }

    bool data_imm(const Insn& d, uint8_t live) {
        uint32_t w = d.w;
        int n = (w >> 31) ? 8 : 4;
        uint32_t rd = w & 31, rn = bits(w, 9, 5);
        if ((w & 0x1F000000) == 0x10000000) {                                               // ADR, ADRP
            int64_t v = sx(bits(w, 23, 5) << 2 | bits(w, 30, 29), 21);
            uint64_t a = (w >> 31) ? (d.pc & ~0xFFFull) + static_cast<uint64_t>(v) * 4096 : d.pc + static_cast<uint64_t>(v);
            int t = dst(zr(rd), T1); a_.li(t, a); put(zr(rd), t); return true;
        }
        if ((w & 0x1F800000) == 0x11000000) {                                               // ADD, SUB immediate
            uint64_t imm = static_cast<uint64_t>(bits(w, 21, 10)) << ((w >> 22 & 1) ? 12 : 0);
            bool sub = w >> 30 & 1, s = w >> 29 & 1;
            int x = get(spr(rn), T1), r = s ? zr(rd) : spr(rd), t = r == kZr ? static_cast<int>(X0) : dst(r, T1);
            if (!s && n == 8 && imm < 2048) { a_.addi(t, x, sub ? -static_cast<int64_t>(imm) : static_cast<int64_t>(imm)); put(r, t); return true; }
            a_.li(T2, imm);
            alu(sub ? SUB : ADD, n, t, x, T2, s ? live : 0, false, sub, false, !s && live);
            put(r, t); return true;
        }
        if ((w & 0x1F800000) == 0x12000000) {                                               // AND, ORR, EOR, ANDS immediate
            uint64_t imm; if (!logic_imm(w, n, imm)) return false;
            uint32_t op = bits(w, 30, 29);
            int x = get(zr(rn), T1), r = op == 3 ? zr(rd) : spr(rd), t = r == kZr ? static_cast<int>(X0) : dst(r, T1);
            a_.li(T2, imm);
            alu(op == 1 ? OR : op == 2 ? XOR : AND, n, t, x, T2, op == 3 ? live : 0, false, false, false, op != 3 && live);
            put(r, t); return true;
        }
        if ((w & 0x1F800000) == 0x12800000) {                                               // MOVN, MOVZ, MOVK
            uint32_t op = bits(w, 30, 29); int sh = static_cast<int>(bits(w, 22, 21)) * 16;
            uint64_t imm = static_cast<uint64_t>(bits(w, 20, 5)) << sh;
            if (op == 1 || (n == 4 && sh > 16)) return false;
            int r = zr(rd), t = dst(r, T1);
            if (op == 3) {
                int x = get(r, T1);
                a_.li(T2, ~(0xFFFFull << sh)); a_.and_(t, x, T2);
                if (imm) { a_.li(T2, imm); a_.or_(t, t, T2); }
                if (n == 4) a_.zext(t, t, 4);
            } else { if (op == 0) imm = ~imm; if (n == 4) imm &= 0xFFFFFFFF; a_.li(t, imm); }
            put(r, t); return true;
        }
        if ((w & 0x1F800000) == 0x13000000) {                                               // SBFM, BFM, UBFM
            uint32_t op = bits(w, 30, 29); int R = static_cast<int>(bits(w, 21, 16)), S = static_cast<int>(bits(w, 15, 10)), size = 8 * n;
            if (op == 3 || (w >> 22 & 1) != (w >> 31) || R >= size || S >= size) return false;
            int x = get(zr(rn), T1), r = zr(rd), t = T2;
            if (S >= R) {                                                                   // extract bits S..R
                int len = S - R + 1;
                if (op == 1) {
                    a_.slli(T2, x, 64 - 1 - S); a_.srli(T2, T2, 64 - len);
                    a_.li(T3, len == 64 ? ~0ull : (1ull << len) - 1); a_.not_(T3, T3);
                    a_.and_(T3, get(r, T4), T3); a_.or_(T2, T2, T3);
                } else { a_.slli(T2, x, 63 - S); if (op == 0) a_.srai(T2, T2, 64 - len); else a_.srli(T2, T2, 64 - len); }
            } else {                                                                        // insert S + 1 low bits at size - R
                int len = S + 1, pos = size - R;
                if (op == 1) {
                    uint64_t m = ((1ull << len) - 1) << pos;
                    a_.li(T3, m); a_.slli(T2, x, pos); a_.and_(T2, T2, T3); a_.not_(T3, T3);
                    a_.and_(T3, get(r, T4), T3); a_.or_(T2, T2, T3);
                } else { a_.slli(T2, x, 64 - len); if (op == 0) a_.srai(T2, T2, 64 - len - pos); else a_.srli(T2, T2, 64 - len - pos); }
            }
            if (n == 4) a_.zext(T2, T2, 4);
            put(r, t); return true;
        }
        if ((w & 0x7FA00000) == 0x13800000) {                                               // EXTR
            int amt = static_cast<int>(bits(w, 15, 10));
            int hi = get(zr(rn), T1), lo = get(zr(bits(w, 20, 16)), T2);
            if (amt == 0) a_.mv(T3, lo);
            else if (n == 8) { a_.srli(T3, lo, amt); a_.slli(T4, hi, 64 - amt); a_.or_(T3, T3, T4); }
            else { a_.zext(T3, lo, 4); a_.srli(T3, T3, amt); a_.slli(T4, hi, 32 - amt); a_.or_(T3, T3, T4); }
            if (n == 4) a_.zext(T3, T3, 4);
            put(zr(rd), T3); return true;
        }
        return false;
    }

    void select(const Insn& d, int cc, int r, int n, int t_true, int t_false) {
        (void)d;
        auto skip = a_.new_label();
        setcc(T4, 16 + cc);
        if (n == 4) a_.zext(T3, t_true, 4); else a_.mv(T3, t_true);
        a_.bnez(T4, skip);
        if (n == 4) a_.zext(T3, t_false, 4); else a_.mv(T3, t_false);
        a_.bind(skip);
        put(r, T3);
    }

    bool data_reg(const Insn& d, uint8_t live) {
        uint32_t w = d.w;
        int n = (w >> 31) ? 8 : 4;
        uint32_t rd = w & 31, rn = bits(w, 9, 5), rm = bits(w, 20, 16);
        bool s = w >> 29 & 1;
        if ((w & 0x1F000000) == 0x0A000000) {                                               // logical, shifted register
            uint32_t op = bits(w, 30, 29);
            int y = shifted(zr(rm), bits(w, 23, 22), static_cast<int>(bits(w, 15, 10)), n, T2);
            if (w >> 21 & 1) { a_.not_(T2, y); y = T2; }
            int r = zr(rd), t = r == kZr ? static_cast<int>(X0) : dst(r, T1);
            if (op == 1 && rn == 31) { if (r != kZr) { if (n == 4) a_.zext(t, y, 4); else a_.mv(t, y); put(r, t); } return true; }  // MOV, MVN
            int x = get(zr(rn), T1);
            alu(op == 1 ? OR : op == 2 ? XOR : AND, n, t, x, y, op == 3 ? live : 0, false, false, false, op != 3 && live);
            put(r, t); return true;
        }
        if ((w & 0x1F000000) == 0x0B000000) {                                               // ADD, SUB: shifted or extended register
            bool sub = w >> 30 & 1, ext = w >> 21 & 1;
            int x, y, r;
            if (ext) {
                uint32_t opt = bits(w, 15, 13); int sh = static_cast<int>(bits(w, 12, 10));
                if (sh > 4 || bits(w, 23, 22)) return false;
                int m = get(zr(rm), T2), bytes = 1 << (opt & 3);
                if (opt & 4) a_.sext(T2, m, bytes); else a_.zext(T2, m, bytes);
                if (sh) a_.slli(T2, T2, sh);
                y = T2; x = get(spr(rn), T1); r = s ? zr(rd) : spr(rd);
            } else {
                if (bits(w, 23, 22) == 3) return false;
                y = shifted(zr(rm), bits(w, 23, 22), static_cast<int>(bits(w, 15, 10)), n, T2); x = get(zr(rn), T1); r = zr(rd);
            }
            int t = r == kZr ? static_cast<int>(X0) : dst(r, T1);
            alu(sub ? SUB : ADD, n, t, x, y, s ? live : 0, false, sub, false, !s && live);
            put(r, t); return true;
        }
        if ((w & 0x1FE0FC00) == 0x1A000000) {                                               // ADC, SBC
            bool sub = w >> 30 & 1; int r = zr(rd), t = r == kZr ? static_cast<int>(X0) : dst(r, T1);
            if (!s && live) return false;
            alu(sub ? SUB : ADD, n, t, get(zr(rn), T1), get(zr(rm), T2), s ? live : 0, true, true); put(r, t); return true;
        }
        if ((w & 0x3FE00410) == 0x3A400000) {                                               // CCMP, CCMN
            if (!live) return true;
            auto other = a_.new_label(), end = a_.new_label();
            setcc(T0, 16 + static_cast<int>(bits(w, 15, 12)));
            int x = get(zr(rn), T1), y;
            if (w >> 11 & 1) { a_.li(T2, rm); y = T2; } else y = get(zr(rm), T2);
            a_.beqz(T0, other);
            alu((w >> 30 & 1) ? SUB : ADD, n, X0, x, y, live, false, w >> 30 & 1);
            a_.j(end);
            a_.bind(other);
            uint32_t f = w & 15;                                                            // NZCV
            a_.li(T1, (f >> 3 & 1) | (f >> 2 & 1) << 1 | (f >> 1 & 1) << 2 | (f & 1) << 3); write_flags(T1);
            a_.bind(end); return true;
        }
        if ((w & 0x3FE00800) == 0x1A800000) {                                               // CSEL, CSINC, CSINV, CSNEG
            int x = get(zr(rn), T1), y = get(zr(rm), T2);
            bool inv = w >> 30 & 1, inc = w >> 10 & 1;
            if (inv && inc) { a_.sub(T2, X0, y); y = T2; } else if (inv) { a_.not_(T2, y); y = T2; } else if (inc) { a_.addi(T2, y, 1); y = T2; }
            select(d, static_cast<int>(bits(w, 15, 12)), zr(rd), n, x, y); return true;
        }
        if ((w & 0x7FE00000) == 0x1AC00000) {                                               // two sources
            int x = get(zr(rn), T1), y = get(zr(rm), T2), r = zr(rd);
            uint32_t op = bits(w, 15, 10);
            if (op == 2 || op == 3) {                                                       // UDIV, SDIV: x / 0 = 0
                auto zero = a_.new_label();
                if (op == 3) { a_.sext(T1, x, n); a_.sext(T2, y, n); } else { a_.zext(T1, x, n); a_.zext(T2, y, n); }
                a_.mv(T3, X0); a_.beqz(T2, zero);
                if (op == 3) a_.div(T3, T1, T2); else a_.divu(T3, T1, T2);
                a_.bind(zero); if (n == 4) a_.zext(T3, T3, 4); put(r, T3); return true;
            }
            if (op < 8 || op > 11) return false;
            a_.andi(T2, y, 8 * n - 1);
            if (op == 10) a_.sext(T1, x, n); else a_.zext(T1, x, n);
            if (op == 8) a_.sll(T1, T1, T2); else if (op == 9) a_.srl(T1, T1, T2); else if (op == 10) a_.sra(T1, T1, T2);
            else { a_.srl(T3, T1, T2); a_.li(T4, static_cast<uint64_t>(8 * n)); a_.sub(T4, T4, T2); a_.andi(T4, T4, 63); a_.sll(T1, T1, T4); a_.or_(T1, T1, T3); }
            if (n == 4) a_.zext(T1, T1, 4);
            put(r, T1); return true;
        }
        if ((w & 0x7FFF0000) == 0x5AC00000) {                                               // one source
            int r = zr(rd); a_.zext(T1, get(zr(rn), T1), n);
            switch (bits(w, 15, 10)) {
                case 0: bitreverse64(T1); if (n == 4) a_.srli(T1, T1, 32); break;
                case 1: swap_groups(T1, 0x00FF00FF00FF00FFull, 8); break;
                case 2: if (n == 8) { swap_groups(T1, 0x00FF00FF00FF00FFull, 8); swap_groups(T1, 0x0000FFFF0000FFFFull, 16); } else { byteswap64(T1); a_.srli(T1, T1, 32); } break;
                case 3: if (n == 4) return false; byteswap64(T1); break;
                case 4: count_leading(T1); if (n == 4) a_.addi(T1, T1, -32); break;
                case 5: a_.sext(T1, T1, n); a_.srai(T2, T1, 63); a_.xor_(T1, T1, T2); count_leading(T1); a_.addi(T1, T1, n == 4 ? -33 : -1); break;
                default: return false;
            }
            put(r, T1); return true;
        }
        if ((w & 0x1F000000) == 0x1B000000) {                                               // three sources
            uint32_t op = bits(w, 23, 21); bool o0 = w >> 15 & 1; int ra = zr(bits(w, 14, 10)), r = zr(rd);
            int x = get(zr(rn), T1), y = get(zr(rm), T2);
            if (op == 0) a_.mul(T3, x, y);
            else if (n == 4) return false;
            else if (op == 2 && !o0) { a_.mulh(T3, x, y); put(r, T3); return true; }
            else if (op == 6 && !o0) { a_.mulhu(T3, x, y); put(r, T3); return true; }
            else if (op == 1 || op == 5) {
                if (op == 1) { a_.sext(T1, x, 4); a_.sext(T2, y, 4); } else { a_.zext(T1, x, 4); a_.zext(T2, y, 4); }
                a_.mul(T3, T1, T2);
            } else return false;
            int a = get(ra, T4);
            if (o0) a_.sub(T3, a, T3); else a_.add(T3, a, T3);
            if (n == 4) a_.zext(T3, T3, 4);
            put(r, T3); return true;
        }
        return false;
    }

    // ------------------------------------------------------------------ memory
    // V = 1 registers; bytes = 1..16
    bool vld(int v, int base, int bytes) {
        if (vbad(v)) return false;
        if (bytes == 16) { vcfg(16, 8); a_.vload(vr(v), base, 8); return true; }
        a_.load(T1, base, 0, bytes, false); vcfg(16, 64); a_.vmv_vi(vr(v), 0); a_.vmv_sx(vr(v), T1); return true;
    }
    bool vst(int v, int base, int bytes) {
        if (vbad(v)) return false;
        if (bytes == 16) { vcfg(16, 8); a_.vstore(vr(v), base, 8); return true; }
        vcfg(16, 64); a_.vmv_xs(T1, vr(v)); a_.store(T1, base, 0, bytes); return true;
    }
    bool access(uint32_t size, uint32_t opc, bool V, uint32_t rt, int base) {               // address in `base` (scratch or mapped)
        if (V) {
            int bytes = (opc & 2) ? 16 : 1 << size;
            if ((opc & 2) && size) return false;
            return (opc & 1) ? vld(static_cast<int>(rt), base, bytes) : vst(static_cast<int>(rt), base, bytes);
        }
        int bytes = 1 << size, r = zr(rt);
        if (opc == 0) { a_.store(get(r, T1), base, 0, bytes); return true; }
        if (size == 3 && opc >= 2) return opc == 2;                                         // PRFM
        if (size == 2 && opc == 3) return false;
        int t = dst(r, T1);
        a_.load(t, base, 0, bytes, opc >= 2);
        if (opc == 3) a_.zext(t, t, 4);                                                     // sign-extended to 32 bits
        put(r, t); return true;
    }
    int plus(int t, int x, int64_t off) {
        if (off >= -2048 && off < 2048) { if (!off) return x; a_.addi(t, x, off); }
        else { a_.li(T6, static_cast<uint64_t>(off)); a_.add(t, x, T6); }
        return t;
    }

    bool memory(const Insn& d) {
        uint32_t w = d.w;
        uint32_t size = w >> 30, opc = bits(w, 23, 22), rt = w & 31, rn = bits(w, 9, 5);
        bool V = w >> 26 & 1;
        if ((w & 0x3B000000) == 0x39000000) {                                               // unsigned offset
            int scale = V && (opc & 2) ? 4 : static_cast<int>(size);
            return access(size, opc, V, rt, plus(T0, get(spr(rn), T0), static_cast<int64_t>(bits(w, 21, 10)) << scale));
        }
        if ((w & 0x3B200000) == 0x38000000) {                                               // unscaled, pre- and post-index
            uint32_t mode = bits(w, 11, 10); int64_t off = sx(bits(w, 20, 12), 9);
            if (mode == 2) return false;
            int b = get(spr(rn), T0);
            if (mode == 0) return access(size, opc, V, rt, plus(T0, b, off));
            a_.mv(T0, b);
            if (mode == 3) a_.addi(T0, T0, off);
            if (mode == 1) a_.addi(T2, T0, off);
            bool ok = access(size, opc, V, rt, T0);
            put(spr(rn), mode == 1 ? T2 : T0);
            return ok;
        }
        if ((w & 0xBF9F0000) == 0x0D000000) {                                               // LD1, ST1: one lane
            uint32_t op = bits(w, 15, 13), S = w >> 12 & 1, sz = bits(w, 11, 10), Q = w >> 30 & 1; bool L = w >> 22 & 1; int v = static_cast<int>(rt);
            int lg = op == 0 ? 0 : op == 2 && !(sz & 1) ? 1 : op == 4 && sz == 0 ? 2 : op == 4 && sz == 1 && !S ? 3 : -1;
            if (lg < 0 || vbad(v) || (w >> 21 & 1)) return false;
            int k = static_cast<int>((Q << 3 | S << 2 | sz) >> lg); unsigned es = 8u << lg;
            int b = get(spr(rn), T0);
            vcfg(16, es);
            if (L) {
                a_.load(T1, b, 0, 1 << lg, false);
                if (!k) a_.vmv_sx(vr(v), T1);
                else { a_.vmv_vx(1, T1); a_.vsetivli(static_cast<uint32_t>(k) + 1, es); vcfg_reset(); a_.vvi(0x0E, vr(v), 1, k); }
            } else { a_.vvi(0x0F, 1, vr(v), k); a_.vmv_xs(T1, 1); a_.store(T1, b, 0, 1 << lg); }
            return true;
        }
        if ((w & 0x3B200C00) == 0x38200800) {                                               // register offset
            uint32_t opt = bits(w, 15, 13); int scale = V && (opc & 2) ? 4 : static_cast<int>(size);
            int m = get(zr(bits(w, 20, 16)), T2);
            if (opt == 2) a_.zext(T2, m, 4); else if (opt == 6) a_.sext(T2, m, 4); else if (opt == 3 || opt == 7) a_.mv(T2, m); else return false;
            if ((w >> 12 & 1) && scale) a_.slli(T2, T2, scale);
            a_.add(T0, get(spr(rn), T0), T2);
            return access(size, opc, V, rt, T0);
        }
        if ((w & 0x3B000000) == 0x18000000) {                                               // literal
            uint64_t a = d.pc + static_cast<uint64_t>(sx(bits(w, 23, 5), 19) * 4);
            a_.li(T0, a);
            if (V) { if (size == 3) return false; return vld(static_cast<int>(rt), T0, 4 << size); }
            if (size == 3) return true;
            int r = zr(rt), t = dst(r, T1);
            a_.load(t, T0, 0, size == 1 ? 8 : 4, size == 2); put(r, t); return true;
        }
        if ((w & 0x3A000000) == 0x28000000) {                                               // LDP, STP
            uint32_t mode = bits(w, 25, 23); bool L = w >> 22 & 1; uint32_t rt2 = bits(w, 14, 10);
            int bytes = V ? 4 << size : size == 2 ? 8 : 4;
            if (size == 3 || mode > 3 || (!V && size == 1 && (!L || mode == 0))) return false;
            int64_t off = sx(bits(w, 21, 15), 7) * bytes;
            int b = get(spr(rn), T0);
            if (mode == 1) a_.mv(T0, b); else { int p = plus(T0, b, off); if (p != T0) a_.mv(T0, p); }
            if (mode == 1) { a_.mv(T2, b); plus(T2, T2, off); }
            bool ok = true;
            if (V) {
                a_.addi(T3, T0, bytes);
                ok = L ? vld(static_cast<int>(rt), T0, bytes) && vld(static_cast<int>(rt2), T3, bytes)
                       : vst(static_cast<int>(rt), T0, bytes) && vst(static_cast<int>(rt2), T3, bytes);
            } else if (L) {
                a_.load(T3, T0, 0, bytes, size == 1); a_.load(T4, T0, bytes, bytes, size == 1);
                put(zr(rt), T3); put(zr(rt2), T4);
            } else { a_.store(get(zr(rt), T1), T0, 0, bytes); a_.store(get(zr(rt2), T1), T0, bytes, bytes); }
            if (mode == 1) put(spr(rn), T2); else if (mode == 3) put(spr(rn), T0);
            return ok;
        }
        if ((w & 0x3F000000) == 0x08000000) {                                               // exclusive, acquire / release, CAS
            uint32_t o2 = w >> 23 & 1, L = w >> 22 & 1, o1 = w >> 21 & 1; int rs = zr(bits(w, 20, 16)), bytes = 1 << size;
            a_.mv(T0, get(spr(rn), T0));
            if (o2 && !o1) {                                                                // LDAR, STLR
                if (L) { a_.fence(15, 15); a_.load(T1, T0, 0, bytes, false); a_.fence(2, 3); put(zr(rt), T1); }
                else { a_.fence(3, 1); a_.store(get(zr(rt), T1), T0, 0, bytes); a_.fence(15, 15); }
                return true;
            }
            if (size < 2) return false;
            if (o2 && o1) {                                                                 // CAS{A}{L}
                auto top = a_.new_label(), out = a_.new_label();
                a_.sext(T2, get(rs, T2), bytes); int v = get(zr(rt), T3);
                a_.bind(top); a_.amo(2, T1, T0, X0, bytes); a_.bne(T1, T2, out); a_.amo(3, T4, T0, v, bytes); a_.bnez(T4, top); a_.bind(out);
                a_.zext(T1, T1, bytes); put(rs, T1); return true;
            }
            if (o1) return false;                                                           // pairs
            if (L) { a_.amo(2, T1, T0, X0, bytes); a_.zext(T1, T1, bytes); put(zr(rt), T1); }
            else { a_.amo(3, T2, T0, get(zr(rt), T1), bytes); a_.snez(T2, T2); put(rs, T2); }
            return true;
        }
        if ((w & 0x3F200C00) == 0x19000000) {                                               // LDAPUR, STLUR
            a_.fence(3, 3);
            bool ok = access(size, opc, false, rt, plus(T0, get(spr(rn), T0), sx(bits(w, 20, 12), 9)));
            a_.fence(3, 3);
            return ok;
        }
        if ((w & 0x3F200C00) == 0x38200000) {                                               // LSE atomics
            if (size < 2) return false;
            int bytes = 1 << size, v = get(zr(bits(w, 20, 16)), T1);
            uint32_t op = bits(w, 14, 12); bool swp = w >> 15 & 1;
            a_.mv(T0, get(spr(rn), T0));
            static constexpr uint32_t f5[8] = {0, 12, 4, 8, 20, 16, 28, 24};                // add clr eor set smax smin umax umin
            if (swp && op) return false;
            if (!swp && op == 1) { a_.not_(T1, v); v = T1; }
            a_.amo(swp ? 1 : f5[op], T2, T0, v, bytes);
            a_.zext(T2, T2, bytes); put(zr(rt), T2); return true;
        }
        return false;
    }

    // ------------------------------------------------------------------ FP and NEON
    void to_f(int f, int v, bool dbl) { fp_ = true; vcfg(16, dbl ? 64 : 32); a_.vfmv_fs(f, vr(v)); }
    void from_f(int v, int f, bool dbl) { fp_ = true; vcfg(16, 64); a_.vmv_vi(vr(v), 0); vcfg(16, dbl ? 64 : 32); a_.vfmv_sf(vr(v), f); }
    void clear_high(int v, bool q) { if (!q) { vcfg(16, 64); a_.vmv_xs(T6, vr(v)); a_.vmv_vi(vr(v), 0); a_.vmv_sx(vr(v), T6); } }

    bool fp_simd(const Insn& d, uint8_t live) {
        uint32_t w = d.w;
        int rd = static_cast<int>(w & 31), rn = static_cast<int>(bits(w, 9, 5)), rm = static_cast<int>(bits(w, 20, 16));
        uint32_t ft = bits(w, 23, 22); bool dbl = ft == 1;
        if ((w & 0x5F200000) == 0x1E200000 && ft < 2) {
            if ((w & 0x0000FC00) == 0) {                                                    // int <-> FP
                int n = (w >> 31) ? 8 : 4; uint32_t rmode = bits(w, 20, 19), op = bits(w, 18, 16);
                if (op == 6 || op == 7) {                                                   // FMOV
                    if (rmode || (n == 8) != dbl) return false;
                    if (op == 7) { if (vbad(rd)) return false; a_.zext(T1, get(zr(w >> 5 & 31), T1), n); vcfg(16, 64); a_.vmv_vi(vr(rd), 0); a_.vmv_sx(vr(rd), T1); }
                    else { if (vbad(rn)) return false; vcfg(16, 64); a_.vmv_xs(T1, vr(rn)); a_.zext(T1, T1, n); put(zr(w & 31), T1); }
                    return true;
                }
                if (op == 2 || op == 3) {                                                   // SCVTF, UCVTF
                    if (rmode || vbad(rd)) return false;
                    fp_ = true; int x = get(zr(w >> 5 & 31), T1);
                    if (op == 2) a_.sext(T1, x, n); else a_.zext(T1, x, n);
                    a_.fp(0x1A, dbl, 7, 0, T1, op == 2 ? 2 : 3); from_f(rd, 0, dbl); return true;
                }
                if (op < 2 && !vbad(rn)) {                                                  // FCVT{N,P,M,Z}{S,U}: saturating, NaN -> 0
                    static constexpr uint32_t rmv[4] = {0, 3, 2, 1};
                    to_f(0, rn, dbl);
                    a_.fp(0x18, dbl, rmv[rmode], T1, 0, static_cast<int>((n == 8 ? 2 : 0) + op));
                    a_.fp(0x14, dbl, 2, T2, 0, 0); a_.sub(T2, X0, T2); a_.and_(T1, T1, T2);
                    if (n == 4) a_.zext(T1, T1, 4);
                    put(zr(w & 31), T1); return true;
                }
                return false;
            }
            if (w >> 31) return false;
            if (vbad(rn)) return false;
            if ((w & 0x0000FC07) == 0x2000) {                                               // FCMP, FCMPE
                if (!live) return true;
                to_f(0, rn, dbl);
                if (w >> 3 & 1) a_.fp(0x1E, dbl, 0, 1, X0, 0); else { if (vbad(rm)) return false; to_f(1, rm, dbl); }
                // less: N; equal: Z C; greater: C; unordered: C V
                a_.fp(0x14, dbl, 2, T1, 0, 1); a_.fp(0x14, dbl, 1, T2, 0, 1); a_.fp(0x14, dbl, 1, T3, 1, 0);
                a_.or_(T4, T1, T2); a_.or_(T4, T4, T3); a_.xori(T4, T4, 1);                 // unordered
                a_.xori(T3, T2, 1);                                                         // C = !less
                a_.slli(T1, T1, 1); a_.slli(T3, T3, 2); a_.slli(T4, T4, 3);
                a_.or_(T1, T1, T2); a_.or_(T1, T1, T3); a_.or_(T1, T1, T4);
                write_flags(T1); return true;
            }
            if (vbad(rd)) return false;
            if ((w & 0x00001C00) == 0x1000) {                                               // FMOV immediate
                uint32_t i8 = bits(w, 20, 13); uint64_t s = i8 >> 7, e = i8 >> 6 & 1, f = i8 & 63, v;
                if (dbl) v = s << 63 | (e ^ 1) << 62 | (e ? 0xFFull : 0) << 54 | f << 48;
                else v = s << 31 | (e ^ 1) << 30 | (e ? 0x1Full : 0) << 25 | f << 19;
                a_.li(T1, v); vcfg(16, 64); a_.vmv_vi(vr(rd), 0); a_.vmv_sx(vr(rd), T1); return true;
            }
            if ((w & 0x00007C00) == 0x4000) {                                               // one source
                uint32_t op = bits(w, 20, 15);
                to_f(0, rn, dbl);
                switch (op) {
                    case 0: break;
                    case 1: a_.fp(0x04, dbl, 2, 0, 0, 0); break;
                    case 2: a_.fp(0x04, dbl, 1, 0, 0, 0); break;
                    case 3: a_.fp(0x0B, dbl, 7, 0, 0, 0); break;
                    case 4: if (!dbl) return false; a_.fp(0x08, 0, 7, 0, 0, 1); from_f(rd, 0, false); return true;
                    case 5: if (dbl) return false; a_.fp(0x08, 1, 7, 0, 0, 0); from_f(rd, 0, true); return true;
                    default: return false;
                }
                from_f(rd, 0, dbl); return true;
            }
            if (vbad(rm)) return false;
            if ((w & 0x00000C00) == 0x0800) {                                               // two sources
                static constexpr uint32_t f5[4] = {2, 3, 0, 1};
                uint32_t op = bits(w, 15, 12);
                to_f(0, rn, dbl); to_f(1, rm, dbl);
                if (op < 4) a_.fp(f5[op], dbl, 7, 0, 0, 1);
                else if (op == 6 || op == 7) a_.fp(0x05, dbl, op == 6 ? 1 : 0, 0, 0, 1);    // FMAXNM, FMINNM
                else if (op == 8) { a_.fp(0x02, dbl, 7, 0, 0, 1); a_.fp(0x04, dbl, 1, 0, 0, 0); }
                else return false;
                from_f(rd, 0, dbl); return true;
            }
            if ((w & 0x00000C00) == 0x0C00) {                                               // FCSEL
                auto skip = a_.new_label();
                setcc(T4, 16 + static_cast<int>(bits(w, 15, 12)));
                to_f(0, rn, dbl); to_f(1, rm, dbl);
                a_.bnez(T4, skip); a_.fp(0x04, dbl, 0, 0, 1, 1); a_.bind(skip);
                from_f(rd, 0, dbl); return true;
            }
            return false;
        }
        if ((w & 0x7F200000) == 0x1E000000 && ft < 2) {                                     // SCVTF, UCVTF, FCVTZS, FCVTZU: fixed point
            int n = (w >> 31) ? 8 : 4, fbits = 64 - static_cast<int>(bits(w, 15, 10)); uint32_t op = bits(w, 20, 16);
            bool to_fp = op == 2 || op == 3;
            if ((!to_fp && op != 0x18 && op != 0x19) || vbad(to_fp ? rd : rn)) return false;
            fp_ = true;
            uint64_t scale = static_cast<uint64_t>((dbl ? 1023 : 127) + (to_fp ? -fbits : fbits)) << (dbl ? 52 : 23);
            a_.li(T2, scale); a_.fp(0x1E, dbl, 0, 1, T2, 0);
            if (to_fp) {
                int x = get(zr(w >> 5 & 31), T1);
                if (op == 2) a_.sext(T1, x, n); else a_.zext(T1, x, n);
                a_.fp(0x1A, dbl, 7, 0, T1, op == 2 ? 2 : 3); a_.fp(2, dbl, 7, 0, 0, 1); from_f(rd, 0, dbl); return true;
            }
            to_f(0, rn, dbl); a_.fp(2, dbl, 7, 0, 0, 1);
            a_.fp(0x18, dbl, 1, T1, 0, static_cast<int>((n == 8 ? 2 : 0) + (op & 1)));
            a_.fp(0x14, dbl, 2, T2, 0, 0); a_.sub(T2, X0, T2); a_.and_(T1, T1, T2);
            if (n == 4) a_.zext(T1, T1, 4);
            put(zr(w & 31), T1); return true;
        }
        if ((w & 0xFF000000) == 0x1F000000 && ft < 2) {                                     // FMADD, FMSUB, FNMADD, FNMSUB
            int ra = static_cast<int>(bits(w, 14, 10));
            if (vbad(rd) || vbad(rn) || vbad(rm) || vbad(ra)) return false;
            to_f(0, rn, dbl); to_f(1, rm, dbl); to_f(2, ra, dbl);
            bool o1 = w >> 21 & 1, o0 = w >> 15 & 1;                                        // a + nm, a - nm, -a - nm, -a + nm
            a_.fma(!o1 ? (o0 ? 0x4B : 0x43) : (o0 ? 0x47 : 0x4F), dbl, 0, 0, 1, 2);
            from_f(rd, 0, dbl); return true;
        }
        return neon(d);
    }

    // vd = 16 bytes picked from vn (0..15) and vm (16..31); idx(k) names the source of byte k, or -1 for zero
    template <class Fn> void permute(int rd, int vn, int vm, Fn&& idx) {
        uint64_t n[2] = {0, 0}, m[2] = {0, 0};
        for (int k = 0; k < 16; ++k) {
            int s = idx(k);
            n[k / 8] |= static_cast<uint64_t>(s >= 0 && s < 16 ? s : 255) << (8 * (k % 8));
            m[k / 8] |= static_cast<uint64_t>(s >= 16 ? s - 16 : 255) << (8 * (k % 8));
        }
        auto konst = [&](int v, const uint64_t* c) { a_.li(T1, c[1]); a_.li(T2, c[0]); vcfg(16, 64); a_.vmv_vx(v, T1); a_.vmv_sx(v, T2); };
        konst(1, n); konst(2, m);
        vcfg(16, 8);
        a_.vvv(0x0C, 3, vn, 1); a_.vvv(0x0C, 0, vm, 2);                                     // vrgather.vv
        vcfg(16, 64); a_.vvv(0x0A, vr(rd), 3, 0);
    }

    bool neon(const Insn& d) {
        uint32_t w = d.w;
        if ((w >> 31) || !((w & 0x0E000000) == 0x0E000000)) return false;
        bool q = w >> 30 & 1, U = w >> 29 & 1, scalar = w >> 28 & 1;
        int rd = static_cast<int>(w & 31), rn = static_cast<int>(bits(w, 9, 5)), rm = static_cast<int>(bits(w, 20, 16));
        uint32_t size = bits(w, 23, 22); unsigned sew = 8u << size;
        bool copy = (w & 0x9FE08400) == 0x0E000400 && !U;                                   // these name a general register
        bool gd = copy && (bits(w, 14, 11) == 5 || bits(w, 14, 11) == 7), gn = copy && (bits(w, 14, 11) == 1 || bits(w, 14, 11) == 3);
        if ((vbad(rd) && !gd) || (vbad(rn) && !gn)) return false;
        int vd = vr(rd), vn = vr(rn), vm = vr(rm);
        // FMUL, FMLA, FMLS by element (vector and scalar)
        if ((w & 0x8F000400) == 0x0F000000 && (size == 2 || size == 3) && !U) {
            uint32_t op = bits(w, 15, 12), H = w >> 11 & 1, L = w >> 21 & 1;
            if ((op != 9 && op != 1 && op != 5) || vbad(rm)) return false;
            unsigned es = size == 3 ? 64 : 32; int idx = static_cast<int>(size == 3 ? H : H << 1 | L);
            fp_ = true;
            if (idx) { vcfg(16, es); a_.vvi(0x0F, 1, vm, idx); a_.vfmv_fs(0, 1); } else { vcfg(16, es); a_.vfmv_fs(0, vm); }
            if (scalar) {
                bool dd = es == 64;
                to_f(1, rn, dd);
                if (op == 9) a_.fp(2, dd, 7, 0, 1, 0);
                else { to_f(2, rd, dd); a_.fma(op == 1 ? 0x43 : 0x4B, dd, 0, 1, 0, 2); }
                from_f(rd, 0, dd); return true;
            }
            vcfg(16, es);
            a_.vop(op == 9 ? 0x24 : op == 1 ? 0x2C : 0x2F, 5, vd, vn, 0);                   // vfmul.vf, vfmacc.vf, vfnmsac.vf
            clear_high(rd, q); return true;
        }
        if (scalar) {
            if ((w & 0xDFBFFC00) == 0x5E21D800) {                                           // SCVTF, UCVTF from an FP register
                bool dd = size & 1;
                vcfg(16, dd ? 64 : 32); a_.vmv_xs(T1, vn); if (U && !dd) a_.zext(T1, T1, 4);
                fp_ = true; a_.fp(0x1A, dd, 7, 0, T1, U ? 3 : 2); from_f(rd, 0, dd); return true;
            }
            if ((w & 0xFFE0FC00) == 0x5E000400) {                                           // DUP element, scalar
                uint32_t imm5 = bits(w, 20, 16);
                int lg = imm5 & 1 ? 0 : imm5 & 2 ? 1 : imm5 & 4 ? 2 : imm5 & 8 ? 3 : -1;
                if (lg < 0) return false;
                vcfg(16, 8u << lg); a_.vvi(0x0F, 1, vn, static_cast<int>(imm5 >> (lg + 1))); a_.vmv_xs(T1, 1); a_.zext(T1, T1, 1 << lg);
                vcfg(16, 64); a_.vmv_vi(vd, 0); a_.vmv_sx(vd, T1); return true;
            }
            if ((w & 0xFFE0FC00) == 0x5EE08400 && !vbad(rm)) { vcfg(16, 64); a_.vvv(0, 1, vn, vm); a_.vmv_vi(vd, 0); a_.vmv_xs(T1, 1); a_.vmv_sx(vd, T1); return true; }  // ADD d
            if ((w & 0xFFFFFC00) == 0x5EF1B800) { vcfg(16, 64); a_.vmv_vi(1, 0); a_.vop(0x00, 2, 1, vn, 1); a_.vmv_xs(T1, 1); a_.vmv_vi(vd, 0); a_.vmv_sx(vd, T1); return true; }  // ADDP d
            return false;
        }
        if ((w & 0x9F200400) == 0x0E200400) {                                               // three registers, same type
            if (vbad(rm)) return false;
            uint32_t op = bits(w, 15, 11);
            auto fin = [&] { clear_high(rd, q); return true; };
            auto mask = [&](uint32_t f6, int a, int b) { vcfg(16, sew); a_.vvv(f6, 0, a, b); a_.vmv_vi(1, 0); a_.vop(0x17, 3, vd, 1, -1, false); return fin(); };
            if (op == 3) {
                vcfg(16, 64);
                switch (U << 2 | size) {
                    case 0: a_.vvv(0x09, vd, vn, vm); break;
                    case 1: a_.vvi(0x0B, 1, vm, -1); a_.vvv(0x09, vd, vn, 1); break;
                    case 2: a_.vvv(0x0A, vd, vn, vm); break;
                    case 3: a_.vvi(0x0B, 1, vm, -1); a_.vvv(0x0A, vd, vn, 1); break;
                    case 4: a_.vvv(0x0B, vd, vn, vm); break;
                    case 5: a_.vvv(0x0B, 1, vn, vm); a_.vvv(0x09, 1, 1, vd); a_.vvv(0x0B, vd, 1, vm); break;   // BSL
                    case 6: a_.vvv(0x0B, 1, vn, vd); a_.vvv(0x09, 1, 1, vm); a_.vvv(0x0B, vd, vd, 1); break;   // BIT
                    default: a_.vvi(0x0B, 2, vm, -1); a_.vvv(0x0B, 1, vn, vd); a_.vvv(0x09, 1, 1, 2); a_.vvv(0x0B, vd, vd, 1); break;
                }
                return fin();
            }
            switch (op) {
                case 0x10: vcfg(16, sew); a_.vvv(U ? 0x02 : 0x00, vd, vn, vm); return fin();
                case 0x11: if (U) return mask(0x18, vn, vm); return false;                  // CMEQ
                case 0x06: return mask(U ? 0x1A : 0x1B, vm, vn);                            // CMHI, CMGT
                case 0x07: vcfg(16, sew); a_.vvv(U ? 0x1A : 0x1B, 0, vn, vm); a_.vmv_vi(1, -1); a_.vop(0x17, 3, vd, 1, 0, false); return fin();   // CMHS, CMGE
                case 0x08: {                                                                // SSHL, USHL: signed byte amount
                    int pad = static_cast<int>(sew) - 8;
                    vcfg(16, sew);
                    if (pad) { a_.li(T1, static_cast<uint64_t>(pad)); a_.vvx(0x25, 2, vm, T1); a_.vvx(0x29, 2, 2, T1); } else a_.vmv_vv(2, vm);
                    a_.li(T2, sew - 1); a_.vvx(0x04, 1, 2, T2); a_.vvv(0x25, 3, vn, 1);     // left, amount clamped
                    a_.vvx(0x1E, 0, 2, T2); a_.vop(0x17, 3, 3, 3, 0, false);                // amount >= width (or negative, replaced next): 0
                    a_.vvi(0x03, 1, 2, 0);                                                  // -amount
                    a_.vmv_vv(2, 1); a_.vvx(0x04, 1, 1, T2); a_.vvv(U ? 0x28 : 0x29, 1, vn, 1);
                    if (U) { a_.vvx(0x1E, 0, 2, T2); a_.vop(0x17, 3, 1, 1, 0, false); }
                    a_.vvx(0x1F, 0, 2, X0); a_.vop(0x17, 0, vd, 3, 1, false);               // amount < 0: the right shift
                    return fin();
                }
                case 0x12: vcfg(16, sew); if (size == 3) return false; a_.vop(0x25, 2, 1, vn, vm); a_.vvv(U ? 0x02 : 0x00, vd, vd, 1); return fin();   // MLA, MLS
                case 0x13: if (U || size == 3) return false; vcfg(16, sew); a_.vop(0x25, 2, vd, vn, vm); return fin();
                case 0x0C: vcfg(16, sew); a_.vvv(U ? 0x06 : 0x07, vd, vn, vm); return fin();
                case 0x0D: vcfg(16, sew); a_.vvv(U ? 0x04 : 0x05, vd, vn, vm); return fin();
                case 0x17: {                                                                // ADDP
                    if (U || !q || size < 2) return false;
                    vcfg(16, 64);
                    if (size == 3) { a_.vmv_xs(T1, vn); a_.vvi(0x0F, 1, vn, 1); a_.vmv_xs(T2, 1); a_.add(T1, T1, T2); a_.vmv_xs(T2, vm); a_.vvi(0x0F, 1, vm, 1); a_.vmv_xs(T3, 1); a_.add(T2, T2, T3); }
                    else {
                        auto pair = [&](int out, int v) {
                            a_.vmv_xs(out, v); a_.srli(T4, out, 32); a_.add(out, out, T4); a_.zext(out, out, 4);
                            a_.vvi(0x0F, 1, v, 1); a_.vmv_xs(T3, 1); a_.srli(T4, T3, 32); a_.add(T3, T3, T4); a_.slli(T3, T3, 32); a_.or_(out, out, T3);
                        };
                        pair(T1, vn); pair(T2, vm);
                    }
                    a_.vmv_vx(vd, T2); a_.vmv_sx(vd, T1); return true;
                }
                default: break;
            }
            bool fd = size & 1; bool hi = size & 2;
            fp_ = true;
            vcfg(16, fd ? 64 : 32);
            if (op == 0x1A && !U) { a_.vfv(hi ? 0x02 : 0x00, vd, vn, vm); return fin(); }   // FADD, FSUB
            if (op == 0x1B && U && !hi) { a_.vfv(0x24, vd, vn, vm); return fin(); }         // FMUL
            if (op == 0x1F && U && !hi) { a_.vfv(0x20, vd, vn, vm); return fin(); }         // FDIV
            if (op == 0x19 && !U) { a_.vfv(hi ? 0x2F : 0x2C, vd, vm, vn); return fin(); }   // FMLA, FMLS
            return false;
        }
        if ((w & 0xBF208C00) == 0x0E000800 && !vbad(rm)) {                                  // UZP, TRN, ZIP
            uint32_t op = bits(w, 14, 12); int eb = 1 << size, total = q ? 16 : 8, cnt = total / eb;
            if ((op & 3) == 0) return false;
            permute(rd, vn, vm, [&](int k) {
                if (k >= total) return -1;
                int e = k / eb, b = k % eb, part = op >> 2, src, el;
                if ((op & 3) == 1) { src = e >= cnt / 2; el = 2 * (e % (cnt / 2)) + part; }
                else if ((op & 3) == 2) { src = e & 1; el = (e & ~1) + part; }
                else { src = e & 1; el = e / 2 + part * cnt / 2; }
                return src * 16 + el * eb + b;
            });
            return true;
        }
        if ((w & 0x9F200C00) == 0x0E200000 && (bits(w, 15, 12) == 12 || bits(w, 15, 12) == 8 || bits(w, 15, 12) == 10) && size < 3 && !vbad(rm)) {
            uint32_t op = bits(w, 15, 12);                                                  // SMULL, UMULL, SMLAL, UMLAL, SMLSL, UMLSL
            int s1 = vn, s2 = vm;
            vcfg(16, 64);
            if (q) { a_.vvi(0x0F, 1, vn, 1); a_.vvi(0x0F, 2, vm, 1); s1 = 1; s2 = 2; }
            vcfg(16, 2 * sew);
            a_.vop(0x12, 2, 3, s1, U ? 6 : 7); a_.vop(0x12, 2, 0, s2, U ? 6 : 7);           // widen both, then multiply
            if (op == 12) a_.vop(0x25, 2, vd, 3, 0);
            else { a_.vop(0x25, 2, 3, 3, 0); a_.vvv(op == 8 ? 0x00 : 0x02, vd, vd, 3); }
            return true;
        }
        if ((w & 0x9FE08400) == 0x0E000400) {                                               // copy
            uint32_t imm5 = bits(w, 20, 16), imm4 = bits(w, 14, 11);
            int lg = imm5 & 1 ? 0 : imm5 & 2 ? 1 : imm5 & 4 ? 2 : imm5 & 8 ? 3 : -1;
            if (lg < 0) return false;
            int idx = static_cast<int>(imm5 >> (lg + 1)); unsigned es = 8u << lg;
            auto elt = [&](int r, int v, int k) { vcfg(16, es); if (k) { a_.vvi(0x0F, 1, v, k); a_.vmv_xs(r, 1); } else a_.vmv_xs(r, v); };
            auto ins = [&](int k, int r) {
                vcfg(16, es);
                if (!k) { a_.vmv_sx(vd, r); return; }
                a_.vmv_vx(1, r);                                                            // slide up one element, then stop at k + 1
                a_.vsetivli(static_cast<uint32_t>(k) + 1, es); vcfg_reset(); a_.vvi(0x0E, vd, 1, k);
            };
            if (U) {                                                                        // INS element
                elt(T1, vn, static_cast<int>(imm4 >> lg)); ins(idx, T1); return true;
            }
            switch (imm4) {
                case 0: elt(T1, vn, idx); vcfg(16, es); a_.vmv_vx(vd, T1); clear_high(rd, q); return true;
                case 1: { int x = get(zr(w >> 5 & 31), T1); vcfg(16, es); a_.vmv_vx(vd, x); clear_high(rd, q); return true; }
                case 3: ins(idx, get(zr(w >> 5 & 31), T1)); return true;
                case 5: elt(T1, vn, idx); if (!q) a_.zext(T1, T1, 4); put(zr(w & 31), T1); return true;   // SMOV
                case 7: elt(T1, vn, idx); a_.zext(T1, T1, 1 << lg); put(zr(w & 31), T1); return true;     // UMOV
                default: return false;
            }
        }
        if ((w & 0x9FF80400) == 0x0F000400) {                                               // modified immediate
            uint32_t cm = bits(w, 15, 12), op = U; uint64_t i8 = bits(w, 18, 16) << 5 | bits(w, 9, 5), v = 0;
            if (cm < 8 && !(cm & 1)) { v = i8 << (8 * (cm >> 1)); v |= v << 32; }
            else if (cm >= 8 && cm < 12 && !(cm & 1)) { v = i8 << (8 * (cm >> 1 & 1)); v |= v << 16; v |= v << 32; }
            else if (cm == 14 && !op) { v = i8 * 0x0101010101010101ull; }
            else if (cm == 14) { for (int k = 0; k < 8; ++k) if (i8 >> k & 1) v |= 0xFFull << (8 * k); op = 0; }
            else if (cm == 15 && !op) { v = (i8 >> 7) << 31 | (i8 & 64 ? 0x3E000000ull : 0x40000000ull) | (i8 & 63) << 19; v |= v << 32; }
            else if (cm == 15 && q) { v = (i8 >> 7) << 63 | (i8 & 64 ? 0x3FC0000000000000ull : 0x4000000000000000ull) | (i8 & 63) << 48; op = 0; }
            else return false;
            if (op) v = ~v;
            a_.li(T1, v); vcfg(16, 64);
            if (q) a_.vmv_vx(vd, T1); else { a_.vmv_vi(vd, 0); a_.vmv_sx(vd, T1); }
            return true;
        }
        if ((w & 0x9F800400) == 0x0F000400) {                                               // shift by immediate
            uint32_t immh = bits(w, 22, 19), immb = bits(w, 22, 16), op = bits(w, 15, 11);
            int lg = immh & 8 ? 3 : immh & 4 ? 2 : immh & 2 ? 1 : 0; unsigned es = 8u << lg;
            auto sh = [&](uint32_t f6, int out, int v, int k) { if (k < 32) a_.vvi(f6, out, v, k); else { a_.li(T1, static_cast<uint64_t>(k)); a_.vvx(f6, out, v, T1); } };
            if (op == 0 || op == 2) {                                                       // SSHR/USHR, SSRA/USRA
                int k = static_cast<int>(2 * es - immb); vcfg(16, es);
                int out = op ? 1 : vd;
                if (k == static_cast<int>(es)) { if (U) a_.vmv_vi(out, 0); else sh(0x29, out, vn, k - 1); } else sh(U ? 0x28 : 0x29, out, vn, k);
                if (op) a_.vvv(0x00, vd, vd, 1);
                clear_high(rd, q); return true;
            }
            if (op == 0x0A && !U) { vcfg(16, es); sh(0x25, vd, vn, static_cast<int>(immb - es)); clear_high(rd, q); return true; }
            if (op == 0x14 && lg < 3) {                                                     // SSHLL, USHLL (SXTL, UXTL)
                int src = vn;
                if (q) { vcfg(16, 64); a_.vvi(0x0F, 1, vn, 1); src = 1; } else if (vn == vd) { vcfg(16, 64); a_.vmv_vv(1, vn); src = 1; }
                vcfg(16, 2 * es); a_.vop(0x12, 2, vd, src, U ? 6 : 7);                      // vzext.vf2 / vsext.vf2
                if (immb != es) sh(0x25, vd, vd, static_cast<int>(immb - es));
                return true;
            }
            return false;
        }
        if ((w & 0x9F3E0C00) == 0x0E200800) {                                               // two registers, misc
            uint32_t op = bits(w, 16, 12);
            if (op >= 8 && op <= 10 && !(U && op == 10)) {                                  // CMGT, CMGE, CMEQ, CMLE, CMLT against zero
                vcfg(16, sew);
                bool inv = false;
                if (op == 9 && !U) a_.vvi(0x18, 0, vn, 0);
                else if (op == 10) a_.vvx(0x1B, 0, vn, X0);
                else if (op == 8 && U) { a_.vvx(0x1B, 0, vn, X0); inv = true; }             // >= 0
                else { a_.vmv_vi(1, 0); a_.vvv(0x1B, 0, 1, vn); inv = op == 9; }            // > 0, <= 0
                a_.vmv_vi(1, inv ? -1 : 0); a_.vop(0x17, 3, vd, 1, inv ? 0 : -1, false);
                clear_high(rd, q); return true;
            }
            if (op == 0x05 && !U && size == 0) {                                            // CNT
                vcfg(16, 8);
                a_.li(T1, 0x55); a_.vvi(0x28, 1, vn, 1); a_.vvx(0x09, 1, 1, T1); a_.vvv(0x02, 1, vn, 1);
                a_.li(T1, 0x33); a_.vvi(0x28, 2, 1, 2); a_.vvx(0x09, 2, 2, T1); a_.vvx(0x09, 1, 1, T1); a_.vvv(0x00, 1, 1, 2);
                a_.vvi(0x28, 2, 1, 4); a_.vvv(0x00, 1, 1, 2); a_.vvi(0x09, vd, 1, 15);
                clear_high(rd, q); return true;
            }
            if (op == 0x12 && !U && size < 3) {                                             // XTN{2}
                int eb = 1 << size;                                                         // XTN2 keeps the low half of vd
                permute(rd, vn, vd, [&](int k) { return q && k < 8 ? 16 + k : !q && k >= 8 ? -1 : 2 * (k % 8 / eb) * eb + k % eb; });
                return true;
            }
            if (op == 0x02 && size < 3) {                                                   // SADDLP, UADDLP
                vcfg(16, 2 * sew);
                int k = static_cast<int>(sew);
                auto sr = [&](int out, int v) { if (k < 32) a_.vvi(U ? 0x28 : 0x29, out, v, k); else { a_.li(T1, 32); a_.vvx(U ? 0x28 : 0x29, out, v, T1); } };
                sr(1, vn);
                if (k < 32) a_.vvi(0x25, 2, vn, k); else { a_.li(T1, 32); a_.vvx(0x25, 2, vn, T1); }
                sr(2, 2); a_.vvv(0x00, vd, 1, 2); clear_high(rd, q); return true;
            }
            if (op == 0x1D && size < 2) { fp_ = true; vcfg(16, size ? 64 : 32); a_.vop(0x12, 1, vd, vn, U ? 2 : 3); clear_high(rd, q); return true; }   // SCVTF, UCVTF
            if (op == 0x05 && U && size == 0) { vcfg(16, 64); a_.vvi(0x0B, vd, vn, -1); clear_high(rd, q); return true; }   // NOT
            if (op == 0x0B) { vcfg(16, sew); if (U) a_.vvi(0x03, vd, vn, 0); else { a_.vvi(0x03, 1, vn, 0); a_.vvv(0x07, vd, vn, 1); } clear_high(rd, q); return true; }   // NEG, ABS
            return false;
        }
        if ((w & 0x9F3E0C00) == 0x0E300800) {                                               // across lanes
            uint32_t op = bits(w, 16, 12);
            if (op == 0x03 && size == 2 && q && U) {                                        // UADDLV from words
                vcfg(16, 64); a_.vmv_xs(T1, vn); a_.vvi(0x0F, 1, vn, 1); a_.vmv_xs(T2, 1);
                a_.srli(T3, T1, 32); a_.zext(T1, T1, 4); a_.srli(T4, T2, 32); a_.zext(T2, T2, 4);
                a_.add(T1, T1, T3); a_.add(T2, T2, T4); a_.add(T1, T1, T2);
                a_.vmv_vi(vd, 0); a_.vmv_sx(vd, T1); return true;
            }
            if (op == 0x03 && size == 0) {                                                  // SADDLV, UADDLV from bytes
                if (!U) return false;
                vcfg(q ? 16 : 8, 16);
                a_.vvi(0x28, 1, vn, 8); a_.li(T1, 0xFF); a_.vvx(0x09, 2, vn, T1); a_.vvv(0x00, 1, 1, 2);
                a_.vmv_vi(2, 0); a_.vop(0x00, 2, 1, 1, 2);                                  // sum of 16-bit pairs
                vcfg(16, 64); a_.vmv_xs(T1, 1); a_.zext(T1, T1, 2); a_.vmv_vi(vd, 0); a_.vmv_sx(vd, T1); return true;
            }
            if (op == 0x1B && !U) {                                                         // ADDV
                vcfg(q ? 16 : 8, sew); a_.vmv_vi(1, 0); a_.vop(0x00, 2, 1, vn, 1); a_.vmv_xs(T1, 1); a_.zext(T1, T1, static_cast<int>(sew / 8));
                vcfg(16, 64); a_.vmv_vi(vd, 0); a_.vmv_sx(vd, T1); return true;
            }
            return false;
        }
        if ((w & 0xBFE08400) == 0x2E000000 && !vbad(rm)) {                                  // EXT
            int k = static_cast<int>(bits(w, 14, 11));
            if (!q) return false;
            vcfg(16, 8);
            a_.vvi(0x0F, 1, vn, k); a_.vmv_vv(2, vm);
            if (k) a_.vvi(0x0E, 1, 2, 16 - k);
            vcfg(16, 64); a_.vmv_vv(vd, 1); return true;
        }
        return false;
    }
};

} // namespace omnibus::compiler
