#pragma once
// x86-64 front end: integer ISA, SSE/SSE2 (and common SSE4.1) and their VEX forms, AVX2 integer.
//   rax..r15 -> x10 x13 x12 x11 x8 x9 x14 x15 x16..x23,  ymm0..15 -> v16..v31
//   v0 mask, v1-v3 scratch, v4 = 0;  t0..t6 scratch
#include "omnibus_lifter.hpp"

namespace omnibus::compiler {

class X86FrontEnd final : public FrontEnd {
public:
    using FrontEnd::FrontEnd;

private:
    struct Insn final : InsnInfo {
        uint8_t  rex = 0, opc = 0, map = 0;           // map: 0 one-byte, 1 = 0F, 2 = 0F38, 3 = 0F3A
        bool     p66 = false, f2 = false, f3 = false, lock = false, seg = false, vex = false, vL = false;
        uint8_t  vvvv = 0;
        bool     has_modrm = false, rip = false;
        uint8_t  mod = 0, reg = 0, rm = 0;
        int      base = -1, index = -1, scale = 0;
        int64_t  disp = 0, imm = 0;
        int      size = 4;                            // operand size of the "v" forms
        bool     bad = false;
        [[nodiscard]] bool mem() const { return has_modrm && mod != 3; }
    };
    static constexpr int kGpr[16] = {10, 13, 12, 11, 8, 9, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23};
    static constexpr int RSP_ = 8, RBP_ = 9, RAX_ = 10, RDX_ = 12, RCX_ = 13;
    static int yv(int n) { return 16 + n; }
    static constexpr int VZ = 4;

    bool tso_guest() const override { return true; }
    unsigned insn_align() const override { return 1; }
    void load_guest_state() override {
        for (int k = 0; k < 16; ++k) a_.ld(kGpr[k], GP, 8 * k);
        if (!has_vectors()) return;
        a_.li(T6, 32); a_.vsetvli_x(T6, 8);
        a_.vmv_vi(VZ, 0);
        for (int k = 0; k < 16; ++k) { a_.addi(T6, GP, 256 + 32 * k); a_.vload(yv(k), T6, 8); }
    }
    void save_guest_state() override {
        for (int k = 0; k < 16; ++k) a_.sd(kGpr[k], GP, 8 * k);
        if (!has_vectors()) return;
        a_.li(T6, 32); a_.vsetvli_x(T6, 8);
        for (int k = 0; k < 16; ++k) { a_.addi(T6, GP, 256 + 32 * k); a_.vstore(yv(k), T6, 8); }
    }
    bool saw_simd_ = false;
    bool has_vectors() { if (saw_simd_) vec_ = true; return saw_simd_; }

    // ------------------------------------------------------------------ decoder
    static bool one_byte_modrm(uint8_t o) {
        if (o < 0x40) return (o & 7) < 4;
        switch (o) {
            case 0x63: case 0x69: case 0x6B: case 0x80: case 0x81: case 0x83: case 0x84: case 0x85: case 0x86: case 0x87:
            case 0x88: case 0x89: case 0x8A: case 0x8B: case 0x8D: case 0x8F: case 0xC0: case 0xC1: case 0xC6: case 0xC7:
            case 0xD0: case 0xD1: case 0xD2: case 0xD3: case 0xF6: case 0xF7: case 0xFE: case 0xFF: return true;
            default: return false;
        }
    }
    static bool two_byte_modrm(uint8_t o) {
        return !(o == 0x05 || o == 0x0B || o == 0x31 || o == 0x77 || o == 0xA2 || (o >= 0x80 && o <= 0x8F) || (o >= 0xC8 && o <= 0xCF));
    }

    std::unique_ptr<InsnInfo> decode(uint64_t pc) override {
        auto up = std::make_unique<Insn>();
        Insn& d = *up;
        uint64_t p = pc;
        auto u8 = [&] { return static_cast<uint8_t>(fetch(p++, 1)); };
        auto simm = [&](unsigned n) {
            uint64_t v = fetch(p, n); p += n;
            return static_cast<int64_t>(v << (64 - 8 * n)) >> (64 - 8 * n);
        };
        uint8_t b = u8();
        for (;; b = u8()) {
            if (b == 0x66) d.p66 = true;
            else if (b == 0xF2) d.f2 = true;
            else if (b == 0xF3) d.f3 = true;
            else if (b == 0xF0) d.lock = true;
            else if (b == 0x64 || b == 0x65) d.seg = true;
            else if (b == 0x2E || b == 0x3E || b == 0x26 || b == 0x36) {}   // ignored in 64-bit mode; 3E = notrack
            else break;
            if (p - pc > 14) { d.bad = true; break; }
        }
        if ((b & 0xF0) == 0x40) { d.rex = b; b = u8(); }
        if (b == 0xC5 || b == 0xC4) {
            d.vex = true;
            uint8_t v1 = u8(), pp;
            d.rex = (v1 & 0x80) ? 0 : 4;
            if (b == 0xC4) {
                uint8_t v2 = u8();
                d.rex |= static_cast<uint8_t>(((v1 & 0x40) ? 0 : 2) | ((v1 & 0x20) ? 0 : 1) | ((v2 & 0x80) ? 8 : 0));
                d.map = v1 & 31; v1 = v2;
            } else d.map = 1;
            d.vvvv = static_cast<uint8_t>(~(v1 >> 3) & 15); d.vL = v1 & 4; pp = v1 & 3;
            d.p66 = pp == 1; d.f3 = pp == 2; d.f2 = pp == 3;
            if (d.map < 1 || d.map > 3) d.bad = true;
            d.opc = u8();
        } else if (b == 0x0F) {
            b = u8(); d.map = 1;
            if (b == 0x38) { d.map = 2; b = u8(); }
            else if (b == 0x3A) { d.map = 3; b = u8(); }
            d.opc = b;
        } else d.opc = b;
        d.size = (d.rex & 8) ? 8 : (d.p66 && !d.vex) ? 2 : 4;
        d.has_modrm = d.map == 0 ? one_byte_modrm(d.opc) : d.map == 1 ? two_byte_modrm(d.opc) : true;
        if (d.has_modrm) {
            uint8_t m = u8();
            d.mod = m >> 6; d.reg = static_cast<uint8_t>((m >> 3 & 7) | ((d.rex & 4) << 1)); d.rm = m & 7;
            if (d.mod == 3) d.rm |= static_cast<uint8_t>((d.rex & 1) << 3);
            else {
                if (d.rm == 4) {
                    uint8_t s = u8();
                    d.scale = s >> 6;
                    int ix = (s >> 3 & 7) | ((d.rex & 2) << 2);
                    if (ix != 4) d.index = ix;
                    if ((s & 7) == 5 && d.mod == 0) d.disp = simm(4);
                    else d.base = (s & 7) | ((d.rex & 1) << 3);
                } else if (d.rm == 5 && d.mod == 0) { d.rip = true; d.disp = simm(4); }
                else d.base = d.rm | ((d.rex & 1) << 3);
                if (d.mod == 1) d.disp = simm(1);
                if (d.mod == 2) d.disp = simm(4);
            }
        }
        unsigned iz = d.size == 2 ? 2 : 4;
        if (d.map == 0) {
            uint8_t o = d.opc, g = d.reg & 7;
            if (o < 0x40 && (o & 7) == 4) d.imm = simm(1);
            else if (o < 0x40 && (o & 7) == 5) d.imm = simm(iz);
            else if (o == 0x6A || o == 0x6B || o == 0x80 || o == 0x83 || o == 0xA8 || o == 0xC0 || o == 0xC1 || o == 0xC6 ||
                     (o >= 0xB0 && o < 0xB8) || (o == 0xF6 && g < 2) || (o >= 0x70 && o < 0x80) || o == 0xEB) d.imm = simm(1);
            else if (o == 0x68 || o == 0x69 || o == 0x81 || o == 0xA9 || o == 0xC7 || (o == 0xF7 && g < 2)) d.imm = simm(iz);
            else if (o == 0xE8 || o == 0xE9) d.imm = simm(4);
            else if (o == 0xC2) d.imm = simm(2) & 0xFFFF;
            else if (o >= 0xB8 && o < 0xC0) d.imm = d.size == 8 ? simm(8) : simm(iz);
        } else if (d.map == 1) {
            uint8_t o = d.opc;
            if (o >= 0x80 && o < 0x90) d.imm = simm(4);
            else if ((o >= 0x70 && o < 0x74) || o == 0xA4 || o == 0xAC || o == 0xBA || o == 0xC2 || o == 0xC4 || o == 0xC5 || o == 0xC6) d.imm = simm(1);
        } else if (d.map == 3) d.imm = simm(1);
        d.len = static_cast<unsigned>(p - pc);
        if (d.rip) d.disp += static_cast<int64_t>(p);
        if (d.len > 15) d.bad = true;
        d.pc = pc;
        classify(d);
        return up;
    }

    void classify(Insn& d) {
        uint8_t o = d.opc, g = d.reg & 7;
        uint64_t next = d.pc + d.len;
        auto cc_use = [](int cc) -> uint8_t {
            static constexpr uint8_t t[8] = {fO, fC, fZ, fC | fZ, fS, fP, fS | fO, fS | fO | fZ};
            return t[cc >> 1 & 7];
        };
        if (d.map == 0 && !d.vex) {
            if (o < 0x40 && (o & 7) < 6) {
                d.def = fAll;
                if ((o >> 3) == 2 || (o >> 3) == 3) d.use = fC;
            } else if (o == 0x80 || o == 0x81 || o == 0x83) { d.def = fAll; if (g == 2 || g == 3) d.use = fC; }
            else if (o == 0x84 || o == 0x85 || o == 0xA8 || o == 0xA9 || o == 0x69 || o == 0x6B) d.def = fAll;
            else if ((o == 0xF6 || o == 0xF7) && g != 2) d.def = fAll;
            else if ((o == 0xFE || o == 0xFF) && g < 2) d.def = fS | fZ | fO | fP;
            else if (o == 0xC0 || o == 0xC1 || (o >= 0xD0 && o <= 0xD3)) {
                bool imm1 = o < 0xD2;
                int cnt = o < 0xD0 ? static_cast<int>(d.imm & (((d.rex & 8) != 0) ? 63 : 31)) : 1;
                if (g < 4) d.def = 0; else if (imm1 && cnt != 0) d.def = fAll;
            } else if (o >= 0x70 && o < 0x80) { d.flow = Flow::Cond; d.target = next + static_cast<uint64_t>(d.imm); d.use = cc_use(o & 15); }
            else if (o == 0xEB || o == 0xE9) { d.flow = Flow::Jump; d.target = next + static_cast<uint64_t>(d.imm); }
            else if (o == 0xE8) { d.flow = Flow::Call; d.target = next + static_cast<uint64_t>(d.imm); }
            else if (o == 0xC3 || o == 0xC2) d.flow = Flow::Ret;
            else if (o == 0xCC || o == 0xF4) d.flow = Flow::Stop;
            else if (o == 0xFF && g == 2) d.flow = Flow::CallReg;
            else if (o == 0xFF && g == 4) d.flow = Flow::JumpReg;
            if (o == 0x8D && d.rip) note_code_pointer(static_cast<uint64_t>(d.disp));
            if ((o == 0xC7 || (o >= 0xB8 && o < 0xC0))) note_code_pointer(static_cast<uint64_t>(d.imm));
        } else if (d.map == 1 && !d.vex) {
            if (o >= 0x80 && o < 0x90) { d.flow = Flow::Cond; d.target = next + static_cast<uint64_t>(d.imm); d.use = cc_use(o & 15); }
            else if ((o >= 0x40 && o < 0x50) || (o >= 0x90 && o < 0xA0)) d.use = cc_use(o & 15);
            else if (o == 0x0B) d.flow = Flow::Stop;
            else if (o == 0xA3 || o == 0xAB || o == 0xB3 || o == 0xBB || o == 0xBA) d.def = fC;
            else if (o == 0xAF || o == 0xB0 || o == 0xB1 || o == 0xC0 || o == 0xC1 || o == 0xB8 || o == 0x2E || o == 0x2F) d.def = fAll;
            else if (o == 0xBC || o == 0xBD) d.def = fAll;
            else if (o == 0xA4 || o == 0xAC) { if (d.imm & (d.size == 8 ? 63 : 31)) d.def = fAll; }
        } else if (d.map == 1 && (o == 0x2E || o == 0x2F)) d.def = fAll;
        if (d.vex && d.map == 1 && o == 0x77) saw_simd_ = true;
        bool simd = d.vex || (d.map == 1 && ((o >= 0x10 && o < 0x18) || (o >= 0x28 && o < 0x30) || (o >= 0x50 && o < 0x80) || o == 0xC2 || o == 0xC6 || o >= 0xD0)) ||
                    d.map == 2 || d.map == 3;
        if (simd) saw_simd_ = true;
        if (d.bad) d.flow = Flow::Stop;
    }

    // ------------------------------------------------------------------ operands
    struct Addr { int reg; int64_t off; };
    Addr addr(const Insn& d, int t = T0) {
        if (d.seg) { problem(d.pc, "FS/GS segment access"); return {X0, 0}; }
        if (d.rip) return absolute(static_cast<uint64_t>(d.disp), t);
        int64_t off = d.disp;
        if (d.base < 0 && d.index < 0) return absolute(static_cast<uint64_t>(off), t);
        int r;
        if (d.index >= 0) {
            int ix = kGpr[d.index];
            if (d.scale) { a_.slli(t, ix, d.scale); ix = t; }
            if (d.base >= 0) { a_.add(t, ix, kGpr[d.base]); ix = t; }
            r = ix;
        } else r = kGpr[d.base];
        if (off < -2040 || off > 2040) { a_.li(T6, static_cast<uint64_t>(off)); a_.add(t, r, T6); return {t, 0}; }
        return {r, off};
    }
    Addr absolute(uint64_t a, int t) {
        int64_t lo = static_cast<int64_t>(a << 52) >> 52;
        if (lo > 2040) lo = 0;
        a_.li(t, a - static_cast<uint64_t>(lo));
        return {t, lo};
    }
    int flat(Addr m, int t) { if (m.off == 0) return m.reg; a_.addi(t, m.reg, m.off); return t; }
    void ld(int d, Addr m, int n, bool sign = false) { a_.load(d, m.reg, m.off, n, sign); after_load(); }
    void st(int v, Addr m, int n) { before_store(); a_.store(v, m.reg, m.off, n); }
    void after_load() { if (opt_.memory == MemoryModel::Fences) a_.fence(2, 3); }
    void before_store() { if (opt_.memory == MemoryModel::Fences) a_.fence(3, 1); }

    // Register read: returns a host register whose low n bytes are the operand (upper bits arbitrary).
    int rd_reg(const Insn& d, int r, int n, int t) {
        if (n == 1 && !d.rex && r >= 4 && r < 8) { a_.srli(t, kGpr[r - 4], 8); return t; }     // AH CH DH BH
        return kGpr[r];
    }
    void wr_reg(const Insn& d, int r, int n, int v) {         // v zero-extended for n = 4
        if (n >= 4) { a_.mv(kGpr[r], v); return; }
        int host = kGpr[r], sh = 0;
        if (n == 1 && !d.rex && r >= 4 && r < 8) { host = kGpr[r - 4]; sh = 8; }
        a_.zext(T6, v, n);
        if (sh) a_.slli(T6, T6, sh);
        if (n == 1 && !sh) a_.andi(host, host, -256);
        else if (n == 2) { a_.srli(host, host, 16); a_.slli(host, host, 16); }
        else { a_.li(T5, ~0xFF00ull); a_.and_(host, host, T5); }
        a_.or_(host, host, T6);
    }
    // r/m operand. For memory the address is left in m for a later write-back.
    int rd_rm(const Insn& d, int n, int t, Addr& m, bool sign = false) {
        if (d.mem()) { m = addr(d); ld(t, m, n, sign); return t; }
        return rd_reg(d, d.rm, n, t);
    }
    void wr_rm(const Insn& d, int n, int v, Addr m) { if (d.mem()) st(v, m, n); else wr_reg(d, d.rm, n, v); }

    // ------------------------------------------------------------------ compare + branch
    bool emit_fused(const InsnInfo& ci, const InsnInfo& bi) override {
        const auto& c = static_cast<const Insn&>(ci);
        const auto& b = static_cast<const Insn&>(bi);
        if (c.map != 0 || c.vex || c.lock || c.bad || c.seg) return false;
        uint8_t o = c.opc;
        bool cmp_rr = o == 0x39 || o == 0x3B, cmp_i = (o == 0x81 || o == 0x83) && (c.reg & 7) == 7, cmp_ax = o == 0x3D;
        bool test = o == 0x85 && !c.mem() && c.reg == c.rm;
        if (!(cmp_rr || cmp_i || cmp_ax || test) || c.size == 2) return false;
        int cc = b.opc & 15;
        if ((cc >> 1) == 0 || (cc >> 1) == 5 || ((cc >> 1) == 4 && !test)) return false;    // O, P; S needs a - b
        auto l = target_label(b.target);
        auto ext = [&](int r, int t) { if (c.size == 8) return r; a_.addiw(t, r, 0); return t; };
        int x, y = X0;
        if (test) {
            x = ext(kGpr[c.rm], T1);
            if ((cc >> 1) == 1) { if (cc & 1) a_.j(l); return true; }                       // CF = 0
        } else {
            Addr m{};
            int rm = cmp_ax ? RAX_ : rd_rm(c, c.size, T1, m, true);
            if (c.mem()) { x = T1; } else x = ext(rm, T1);
            if (cmp_rr) y = ext(kGpr[c.reg], T2);
            else if (c.imm != 0) { a_.li(T2, static_cast<uint64_t>(c.imm)); y = T2; }
            if (o == 0x3B) std::swap(x, y);
        }
        switch (cc) {
            case 2:  a_.branch(6, x, y, l); break;
            case 3:  a_.branch(7, x, y, l); break;
            case 4:  a_.branch(0, x, y, l); break;
            case 5:  a_.branch(1, x, y, l); break;
            case 6:  a_.branch(7, y, x, l); break;
            case 7:  a_.branch(6, y, x, l); break;
            case 8:  case 12: a_.branch(4, x, y, l); break;
            case 9:  case 13: a_.branch(5, x, y, l); break;
            case 14: a_.branch(5, y, x, l); break;
            default: a_.branch(4, y, x, l); break;
        }
        return true;
    }

    // ------------------------------------------------------------------ integer instructions
    void push(int v) { st(v, {RSP_, -8}, 8); a_.addi(RSP_, RSP_, -8); }

    void emit(const InsnInfo& ii, uint8_t live) override {
        const auto& d = static_cast<const Insn&>(ii);
        if (d.bad) { unsupported(d); return; }
        size_t before = problems_.size();
        bool ok = d.vex || d.map >= 2 ? simd(d, live) : d.map == 1 ? (two_byte(d, live) || simd(d, live)) : one_byte(d, live);
        if (!ok && problems_.size() == before) unsupported(d);
    }
    void unsupported(const Insn& d) {
        std::ostringstream s; s << "unsupported x86-64 instruction:" << std::hex;
        for (unsigned k = 0; k < d.len; ++k) { unsigned v = static_cast<unsigned>(fetch(d.pc + k, 1)); s << ' ' << (v < 16 ? "0" : "") << v; }
        problem(d.pc, s.str());
    }

    // group: 0 add 1 or 2 adc 3 sbb 4 and 5 sub 6 xor 7 cmp.  d = X0 for cmp.
    void alu_group(int g, int n, int dst, int x, int y, uint8_t live) {
        static constexpr AluOp op[8] = {ADD, OR, ADD, SUB, AND, SUB, XOR, SUB};
        alu(op[g], n, g == 7 ? static_cast<int>(X0) : dst, x, y, live, g == 2 || g == 3);
    }
    void alu_to_rm(const Insn& d, int g, int n, int y, uint8_t live) {
        if (d.lock && d.mem()) { locked(d, g, n, y, live); return; }
        Addr m{};
        int x = rd_rm(d, n, T1, m);
        if (g == 7) { alu_group(g, n, X0, x, y, live); return; }
        int dst = (!d.mem() && n >= 4) ? kGpr[d.rm] : static_cast<int>(T1);
        alu_group(g, n, dst, x, y, live);
        if (dst == T1) wr_rm(d, n, T1, m);
    }
    void locked(const Insn& d, int g, int n, int y, uint8_t live) {
        if (n < 4 || g == 2 || g == 3) { problem(d.pc, "unsupported LOCK form"); return; }
        int p = flat(addr(d), T0);
        a_.mv(T2, y);
        int v = T2;
        uint32_t f5 = 0;
        if (g == 5) { a_.sub(T3, X0, T2); v = T3; }
        else if (g == 1) f5 = 8;
        else if (g == 4) f5 = 12;
        else if (g == 6) f5 = 4;
        a_.amo(f5, T1, p, v, n);
        if (live) alu_group(g, n, T1, T1, T2, live);
    }

    // shifts: g 4/6 shl, 5 shr, 7 sar, 0 rol, 1 ror. Count in `c` (register) or constant k.
    bool shift(const Insn& d, int n, int c, int k, uint8_t live) {
        int g = d.reg & 7;
        if (g == 2 || g == 3) return false;                                                // RCL, RCR
        if (g < 2 && (live & (fC | fO))) return false;
        if (c < 0 && k == 0) { if (n == 4 && !d.mem()) a_.zext(kGpr[d.rm], kGpr[d.rm], 4); return true; }
        Addr m{};
        int x = rd_rm(d, n, T1, m, g == 7);
        if (g == 7) a_.sext(T1, x, n); else a_.zext(T1, x, n);
        int bits = 8 * n;
        if (c >= 0) { a_.andi(T2, c, n == 8 ? 63 : 31); }
        auto skip = a_.new_label();
        bool guarded = c >= 0 && live;                                                      // count 0 leaves flags alone
        if (guarded) a_.beqz(T2, skip);
        if (live) {                                                                         // last bit shifted out -> T4
            if (g == 4 || g == 6) {
                if (c >= 0) { a_.addi(T4, T2, -1); a_.sll(T4, T1, T4); } else a_.slli(T4, T1, k - 1);
                a_.srli(T4, T4, bits - 1);
            } else {
                if (c >= 0) { a_.addi(T4, T2, -1); if (g == 7) a_.sra(T4, T1, T4); else a_.srl(T4, T1, T4); }
                else if (g == 7) a_.srai(T4, T1, k - 1); else a_.srli(T4, T1, k - 1);
            }
            a_.andi(T4, T4, 1);
            if (g == 5) { a_.srli(T3, T1, bits - 1); }                                      // OF (1-bit shifts) = old sign
        }
        auto doit = [&](int dst, int src, uint32_t kind, int amt_reg, int amt) {            // kind 0 sll 1 srl 2 sra
            if (amt_reg >= 0) { if (kind == 0) a_.sll(dst, src, amt_reg); else if (kind == 1) a_.srl(dst, src, amt_reg); else a_.sra(dst, src, amt_reg); }
            else if (kind == 0) a_.slli(dst, src, amt); else if (kind == 1) a_.srli(dst, src, amt); else a_.srai(dst, src, amt);
        };
        int cr = c >= 0 ? static_cast<int>(T2) : -1;
        if (g == 0 || g == 1) {
            if (c >= 0) {
                a_.andi(T2, T2, bits - 1); a_.li(T5, static_cast<uint64_t>(bits)); a_.sub(T5, T5, T2); a_.andi(T5, T5, 63);
                doit(T4, T1, g == 0 ? 0 : 1, T2, 0); doit(T5, T1, g == 0 ? 1 : 0, T5, 0);
            } else {
                k &= bits - 1;
                doit(T4, T1, g == 0 ? 0 : 1, -1, k); doit(T5, T1, g == 0 ? 1 : 0, -1, (bits - k) & 63);
            }
            a_.or_(T1, T4, T5);
        } else doit(T1, T1, g == 5 ? 1 : g == 7 ? 2 : 0, cr, k);
        a_.zext(T1, T1, n);
        if (live) {
            if (g == 4 || g == 6) { a_.srli(T3, T1, bits - 1); a_.xor_(T3, T3, T4); }        // OF = MSB ^ CF
            if (g == 7) a_.mv(T3, X0);
            szp(T2, T1, n, live, T5);
            put_flag(T2, T4, 2); put_flag(T2, T3, 3);
            write_flags(T2);
        }
        if (guarded) {
            a_.bind(skip);
            wr_rm_masked(d, n, T1, m);
        } else wr_rm(d, n, T1, m);
        return true;
    }
    void wr_rm_masked(const Insn& d, int n, int v, Addr m) { a_.zext(v, v, n); wr_rm(d, n, v, m); }

    // CF = OF = overflow bit in t (0/1); SF ZF PF are undefined after a multiply
    void mul_flags(int t) { a_.slli(T5, t, 2); a_.slli(T6, t, 3); a_.or_(T5, T5, T6); write_flags(T5); }

    void imul(const Insn& d, int x, int y, uint8_t live) {
        int n = d.size;
        if (n == 8) {
            if (live) { a_.mulh(T3, x, y); }
            a_.mul(T4, x, y);
            if (live) { a_.srai(T5, T4, 63); a_.xor_(T3, T3, T5); a_.snez(T3, T3); }
            a_.mv(kGpr[d.reg], T4);
        } else {
            a_.sext(T3, x, n); a_.sext(T4, y, n); a_.mul(T4, T3, T4);
            if (live) { a_.sext(T3, T4, n); a_.xor_(T3, T3, T4); a_.snez(T3, T3); }
            if (n == 4) a_.zext(kGpr[d.reg], T4, 4); else wr_reg(d, d.reg, n, T4);
        }
        if (live) mul_flags(T3);
    }

    bool group3(const Insn& d, int n, uint8_t live) {
        int g = d.reg & 7;
        Addr m{};
        int x = rd_rm(d, n, T1, m);
        switch (g) {
            case 0: case 1:
                a_.li(T2, static_cast<uint64_t>(d.imm)); alu(AND, n, X0, x, T2, live); return true;
            case 2: a_.not_(T1, x); if (n == 4) a_.zext(T1, T1, 4); wr_rm(d, n, T1, m); return true;
            case 3: a_.mv(T1, x); alu(SUB, n, T1, X0, T1, live); wr_rm(d, n, T1, m); return true;
            case 4: case 5: {
                bool sg = g == 5;
                if (n == 8) {
                    if (sg) a_.mulh(T3, x, RAX_); else a_.mulhu(T3, x, RAX_);
                    a_.mul(T4, x, RAX_); a_.mv(RAX_, T4); a_.mv(RDX_, T3);
                    if (live) { if (sg) { a_.srai(T4, T4, 63); a_.xor_(T3, T3, T4); } a_.snez(T3, T3); mul_flags(T3); }
                    return true;
                }
                if (sg) { a_.sext(T3, x, n); a_.sext(T4, RAX_, n); } else { a_.zext(T3, x, n); a_.zext(T4, RAX_, n); }
                a_.mul(T4, T3, T4);
                if (live) { if (sg) { a_.sext(T3, T4, n); a_.xor_(T3, T3, T4); } else a_.srli(T3, T4, 8 * n); a_.snez(T3, T3); a_.mv(T2, T3); }
                if (n == 1) { Insn w = d; wr_reg(w, 0, 2, T4); }
                else {
                    a_.srli(T3, T4, 8 * n);
                    if (n == 4) { a_.zext(RAX_, T4, 4); a_.zext(RDX_, T3, 4); }
                    else { wr_reg(d, 0, n, T4); wr_reg(d, 2, n, T3); }
                }
                if (live) mul_flags(T2);
                return true;
            }
            default: {
                bool sg = g == 7;
                auto fine = a_.new_label(), trap = a_.new_label(), done = a_.new_label();
                if (n == 8) {
                    // Only the forms compilers emit: high half = 0 (DIV) or the sign of RAX (IDIV).
                    if (sg) { a_.srai(T3, RAX_, 63); a_.bne(T3, RDX_, trap); } else a_.bnez(RDX_, trap);
                    a_.beqz(x, trap);
                    if (sg) {                                                               // INT64_MIN / -1
                        a_.addi(T3, x, 1); a_.bnez(T3, fine);
                        a_.li(T3, 0x8000000000000000ull); a_.beq(RAX_, T3, trap);
                        a_.bind(fine);
                        a_.div(T4, RAX_, x); a_.rem(RDX_, RAX_, x);
                    } else { a_.divu(T4, RAX_, x); a_.remu(RDX_, RAX_, x); }
                    a_.mv(RAX_, T4);
                } else {
                    if (n == 1) { a_.zext(T3, RAX_, 2); if (sg) a_.sext(T3, T3, 2); }
                    else { a_.zext(T3, RAX_, n); a_.zext(T4, RDX_, n); a_.slli(T4, T4, 8 * n); a_.or_(T3, T3, T4); if (sg && n == 2) a_.sext(T3, T3, 4); }
                    if (sg) a_.sext(T2, x, n); else a_.zext(T2, x, n);
                    a_.beqz(T2, trap);
                    if (sg) { a_.div(T4, T3, T2); a_.rem(T3, T3, T2); a_.sext(T5, T4, n); }
                    else { a_.divu(T4, T3, T2); a_.remu(T3, T3, T2); a_.zext(T5, T4, n); }
                    a_.bne(T5, T4, trap);                                                   // quotient too large: #DE
                    if (n == 1) { a_.zext(T4, T4, 1); a_.zext(T3, T3, 1); a_.slli(T3, T3, 8); a_.or_(T4, T4, T3); wr_reg(d, 0, 2, T4); }
                    else if (n == 4) { a_.zext(RAX_, T4, 4); a_.zext(RDX_, T3, 4); }
                    else { a_.mv(T2, T3); wr_reg(d, 0, n, T4); wr_reg(d, 2, n, T2); }
                }
                a_.j(done);
                a_.bind(trap); a_.ebreak();
                a_.bind(done);
                return !(live);                                                             // flags undefined after DIV
            }
        }
    }

    bool one_byte(const Insn& d, uint8_t live) {
        uint8_t o = d.opc;
        int n = (o & 1) ? d.size : 1;
        Addr m{};
        if (o < 0x40 && (o & 7) < 6) {
            int g = o >> 3, form = o & 7;
            if (form < 2) {
                if (!d.mem() && d.reg == d.rm && (g == 6 || g == 5) && n >= 4 && !live) { a_.mv(kGpr[d.rm], X0); return true; }
                alu_to_rm(d, g, n, rd_reg(d, d.reg, n, T2), live);
            } else if (form < 4) {
                int y = rd_rm(d, n, T1, m), x = rd_reg(d, d.reg, n, T2);
                int dst = n >= 4 ? kGpr[d.reg] : static_cast<int>(T2);
                alu_group(g, n, dst, x, y, live);
                if (g != 7 && n < 4) wr_reg(d, d.reg, n, T2);
            } else {
                a_.li(T2, static_cast<uint64_t>(d.imm));
                int dst = n >= 4 ? RAX_ : static_cast<int>(T1);
                alu_group(g, n, dst, RAX_, T2, live);
                if (g != 7 && n < 4) { Insn w = d; w.rex |= 0x40; wr_reg(w, 0, n, T1); }
            }
            return true;
        }
        int lowreg = (o & 7) | ((d.rex & 1) << 3);
        switch (o) {
            case 0x50: case 0x51: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57:
                if (d.p66) return false;
                push(kGpr[lowreg]); return true;
            case 0x58: case 0x59: case 0x5A: case 0x5B: case 0x5C: case 0x5D: case 0x5E: case 0x5F:
                if (d.p66) return false;
                ld(T1, {RSP_, 0}, 8); a_.addi(RSP_, RSP_, 8); a_.mv(kGpr[lowreg], T1); return true;
            case 0x63:
                if (d.size != 8) return false;
                if (d.mem()) ld(kGpr[d.reg], addr(d), 4, true); else a_.sext(kGpr[d.reg], kGpr[d.rm], 4);
                return true;
            case 0x68: case 0x6A: a_.li(T1, static_cast<uint64_t>(d.imm)); push(T1); return true;
            case 0x69: case 0x6B: { int x = rd_rm(d, d.size, T1, m); a_.li(T2, static_cast<uint64_t>(d.imm)); imul(d, x, T2, live); return true; }
            case 0x80: case 0x81: case 0x83: a_.li(T2, static_cast<uint64_t>(d.imm)); alu_to_rm(d, d.reg & 7, n, T2, live); return true;
            case 0x84: case 0x85: { int x = rd_rm(d, n, T1, m); alu(AND, n, X0, x, rd_reg(d, d.reg, n, T2), live); return true; }
            case 0xA8: case 0xA9: a_.li(T2, static_cast<uint64_t>(d.imm)); alu(AND, n, X0, RAX_, T2, live); return true;
            case 0x86: case 0x87: {
                int y = rd_reg(d, d.reg, n, T2);
                if (d.mem()) {                                                              // always atomic
                    if (n < 4) return false;
                    int p = flat(addr(d), T0);
                    a_.amo(1, T1, p, y, n);
                    if (n == 4) a_.zext(T1, T1, 4);
                    wr_reg(d, d.reg, n, T1);
                } else {
                    a_.zext(T1, rd_reg(d, d.rm, n, T1), n); a_.zext(T2, y, n);
                    wr_reg(d, d.reg, n, T1); wr_reg(d, d.rm, n, T2);
                }
                return true;
            }
            case 0x88: case 0x89: {
                int y = rd_reg(d, d.reg, n, T1);
                if (d.mem()) st(y, addr(d), n);
                else if (n == 4) a_.zext(kGpr[d.rm], y, 4);
                else wr_reg(d, d.rm, n, y);
                return true;
            }
            case 0x8A: case 0x8B:
                if (d.mem() && n >= 4) { ld(kGpr[d.reg], addr(d), n); return true; }
                { int x = rd_rm(d, n, T1, m); if (n == 4) a_.zext(kGpr[d.reg], x, 4); else wr_reg(d, d.reg, n, x); }
                return true;
            case 0x8D: {
                if (!d.mem() || d.seg) return false;
                Addr p = addr(d);
                if (d.size == 8) { a_.addi(kGpr[d.reg], p.reg, p.off); return true; }
                a_.addi(T1, p.reg, p.off);
                if (d.size == 4) alu(ADD, 4, kGpr[d.reg], T1, X0, 0, false, false, false, live != 0);
                else wr_reg(d, d.reg, 2, T1);
                return true;
            }
            case 0x8F:
                if (d.mem()) return false;
                ld(T1, {RSP_, 0}, 8); a_.addi(RSP_, RSP_, 8); a_.mv(kGpr[d.rm], T1); return true;
            case 0x90: case 0x91: case 0x92: case 0x93: case 0x94: case 0x95: case 0x96: case 0x97:
                if (lowreg == 0) return true;                                               // NOP, PAUSE
                a_.zext(T1, RAX_, d.size); a_.zext(T2, kGpr[lowreg], d.size);
                wr_reg(d, 0, d.size, T2); wr_reg(d, lowreg, d.size, T1);
                return true;
            case 0x98:
                a_.sext(T1, RAX_, d.size / 2);
                if (d.size == 4) a_.zext(T1, T1, 4);
                wr_reg(d, 0, d.size, T1); return true;
            case 0x99:
                a_.sext(T1, RAX_, d.size); a_.srai(T1, T1, 63);
                if (d.size == 4) a_.zext(T1, T1, 4);
                wr_reg(d, 2, d.size, T1); return true;
            case 0xA4: case 0xA5: case 0xAA: case 0xAB: {                                   // MOVS, STOS (DF = 0)
                bool movs = o < 0xA8;
                if (d.seg) return false;
                auto top = a_.new_label(), end = a_.new_label();
                if (d.f3 || d.f2) { a_.bind(top); a_.beqz(RCX_, end); }
                if (movs) ld(T1, {kGpr[6], 0}, n); else a_.mv(T1, RAX_);
                st(T1, {kGpr[7], 0}, n);
                if (movs) a_.addi(kGpr[6], kGpr[6], n);
                a_.addi(kGpr[7], kGpr[7], n);
                if (d.f3 || d.f2) { a_.addi(RCX_, RCX_, -1); a_.j(top); }
                a_.bind(end);
                return true;
            }
            case 0xB0: case 0xB1: case 0xB2: case 0xB3: case 0xB4: case 0xB5: case 0xB6: case 0xB7:
                a_.li(T1, static_cast<uint64_t>(d.imm) & 255); wr_reg(d, lowreg, 1, T1); return true;
            case 0xB8: case 0xB9: case 0xBA: case 0xBB: case 0xBC: case 0xBD: case 0xBE: case 0xBF:
                if (d.size == 2) { a_.li(T1, static_cast<uint64_t>(d.imm) & 0xFFFF); wr_reg(d, lowreg, 2, T1); }
                else a_.li(kGpr[lowreg], d.size == 4 ? static_cast<uint64_t>(d.imm) & 0xFFFFFFFF : static_cast<uint64_t>(d.imm));
                return true;
            case 0xC0: case 0xC1: return shift(d, n, -1, static_cast<int>(d.imm & (n == 8 ? 63 : 31)), live);
            case 0xD0: case 0xD1: return shift(d, n, -1, 1, live);
            case 0xD2: case 0xD3: return shift(d, n, RCX_, 0, live);
            case 0xC2: case 0xC3: a_.addi(RSP_, RSP_, 8); if (d.imm) { a_.li(T1, static_cast<uint64_t>(d.imm)); a_.add(RSP_, RSP_, T1); } host_ret(); return true;
            case 0xC6: case 0xC7: {
                if (d.reg & 7) return false;
                uint64_t v = static_cast<uint64_t>(d.imm);
                if (n == 4) v &= 0xFFFFFFFF;
                if (d.mem()) { if (v) a_.li(T1, v); st(v ? static_cast<int>(T1) : static_cast<int>(X0), addr(d), n); }
                else { a_.li(T1, v); wr_reg(d, d.rm, n, T1); }
                return true;
            }
            case 0xC9: a_.mv(RSP_, RBP_); ld(RBP_, {RSP_, 0}, 8); a_.addi(RSP_, RSP_, 8); return true;
            case 0xCC: case 0xF4: a_.ebreak(); return true;
            case 0xE8: a_.li(T1, d.pc + d.len); push(T1); host_call(target_label(d.target)); return true;
            case 0xE9: case 0xEB: a_.j(target_label(d.target)); return true;
            case 0xF6: case 0xF7:
                if (d.lock) return false;
                return group3(d, n, live);
            case 0xFE: case 0xFF: {
                int g = d.reg & 7;
                if (g < 2) {
                    a_.li(T2, 1);
                    if (d.lock && d.mem()) {
                        if (n < 4 || (live & fC)) return false;
                        locked(d, g == 0 ? 0 : 5, n, T2, live); return true;
                    }
                    int x = rd_rm(d, n, T1, m), dst = (!d.mem() && n >= 4) ? kGpr[d.rm] : static_cast<int>(T1);
                    alu(g == 0 ? ADD : SUB, n, dst, x, T2, live, false, false, true);
                    if (dst == T1) wr_rm(d, n, T1, m);
                    return true;
                }
                if (o == 0xFE) return false;
                if (g == 6) { int x = rd_rm(d, 8, T1, m); push(x); return true; }
                if (g != 2 && g != 4) return false;
                int x = rd_rm(d, 8, T0, m);
                a_.mv(T0, x);
                if (g == 4) { jump_dispatch(); return true; }
                a_.li(T1, d.pc + d.len); push(T1); call_dispatch();
                return true;
            }
            default: break;
        }
        if (o >= 0x70 && o < 0x80) { setcc(T1, o & 15); a_.bnez(T1, target_label(d.target)); return true; }
        return false;
    }

    bool two_byte(const Insn& d, uint8_t live) {
        uint8_t o = d.opc;
        int n = (o & 1) ? d.size : 1;
        Addr m{};
        if (o >= 0x80 && o < 0x90) { setcc(T1, o & 15); a_.bnez(T1, target_label(d.target)); return true; }
        if (o >= 0x90 && o < 0xA0) { setcc(T1, o & 15); Addr p{}; if (d.mem()) p = addr(d); wr_rm(d, 1, T1, p); return true; }
        if (o >= 0x40 && o < 0x50) {
            int x = rd_rm(d, d.size, T1, m);
            auto skip = a_.new_label();
            setcc(T2, o & 15);
            if (d.size == 4) { a_.zext(kGpr[d.reg], kGpr[d.reg], 4); if (x != T1) { a_.zext(T1, x, 4); x = T1; } }
            a_.beqz(T2, skip); wr_reg(d, d.reg, d.size, x); a_.bind(skip);
            return true;
        }
        if (o >= 0xC8 && o < 0xD0) {
            int r = kGpr[(o & 7) | ((d.rex & 1) << 3)];
            if (d.size == 2) return false;
            a_.mv(T1, r); byteswap64(T1);
            if (d.size == 4) a_.srli(T1, T1, 32);
            a_.mv(r, T1); return true;
        }
        switch (o) {
            case 0x0B: a_.ebreak(); return true;
            case 0x0D: case 0x18: case 0x1E: case 0x1F: return true;                        // prefetch, ENDBR64, NOP
            case 0xAE:
                if (d.mem()) return false;
                if ((d.reg & 7) < 5) return false;
                a_.fence(15, 15); return true;                                              // LFENCE, MFENCE, SFENCE
            case 0xAF: { int y = rd_rm(d, d.size, T1, m); imul(d, kGpr[d.reg], y, live); return true; }
            case 0xB6: case 0xB7: case 0xBE: case 0xBF: {
                int from = (o & 1) ? 2 : 1; bool sg = o >= 0xBE;
                int x = rd_rm(d, from, T1, m, sg);
                if (!d.mem()) { if (sg) a_.sext(T1, x, from); else a_.zext(T1, x, from); }
                if (sg && d.size == 4) a_.zext(T1, T1, 4);
                wr_reg(d, d.reg, d.size, T1); return true;
            }
            case 0xA3: case 0xAB: case 0xB3: case 0xBB: case 0xBA: {                        // BT, BTS, BTR, BTC
                int op = o == 0xBA ? (d.reg & 7) - 4 : (o - 0xA3) >> 3;
                if (op < 0) return false;
                if (d.lock || (o != 0xBA && d.mem()) || d.size == 2) return false;
                int x = rd_rm(d, d.size, T1, m);
                if (o == 0xBA) a_.li(T2, static_cast<uint64_t>(d.imm)); else a_.mv(T2, kGpr[d.reg]);
                a_.andi(T2, T2, 8 * d.size - 1);
                if (live & fC) {
                    a_.srl(T3, x, T2); a_.andi(T3, T3, 1); a_.slli(T3, T3, 2);
                    if (live & ~fC) { int f = read_flags(T4); a_.andi(T4, f, ~static_cast<int>(fC)); a_.or_(T3, T3, T4); }
                    write_flags(T3);
                }
                if (op == 0) return true;
                a_.li(T3, 1); a_.sll(T3, T3, T2);
                if (op == 1) a_.or_(T1, x, T3); else if (op == 2) { a_.not_(T3, T3); a_.and_(T1, x, T3); } else a_.xor_(T1, x, T3);
                if (d.size == 4) a_.zext(T1, T1, 4);
                wr_rm(d, d.size, T1, m); return true;
            }
            case 0xA4: case 0xA5: case 0xAC: case 0xAD: {                                   // SHLD, SHRD
                if (live || d.size == 2) return false;
                bool left = o < 0xA8; int bits = 8 * d.size;
                Addr p{}; int x = rd_rm(d, d.size, T1, p);
                a_.zext(T1, x, d.size); a_.zext(T3, kGpr[d.reg], d.size);
                if (o & 1) a_.andi(T2, RCX_, bits - 1); else a_.li(T2, static_cast<uint64_t>(d.imm) & static_cast<uint64_t>(bits - 1));
                auto skip = a_.new_label();
                a_.beqz(T2, skip);
                a_.li(T4, static_cast<uint64_t>(bits)); a_.sub(T4, T4, T2);
                if (left) { a_.sll(T1, T1, T2); a_.srl(T3, T3, T4); } else { a_.srl(T1, T1, T2); a_.sll(T3, T3, T4); }
                a_.or_(T1, T1, T3); a_.zext(T1, T1, d.size);
                a_.bind(skip);
                wr_rm(d, d.size, T1, p); return true;
            }
            case 0xB0: case 0xB1: {                                                         // CMPXCHG
                if (n < 4) return false;
                a_.zext(T2, kGpr[d.reg], n);
                if (!d.mem()) return false;
                int p = flat(addr(d), T0);
                auto top = a_.new_label(), out = a_.new_label();
                a_.sext(T3, RAX_, n);
                a_.bind(top);
                a_.amo(2, T1, p, X0, n);
                a_.bne(T1, T3, out);
                a_.amo(3, T4, p, T2, n);
                a_.bnez(T4, top);
                a_.bind(out);
                a_.mv(T2, RAX_);
                if (live) alu(SUB, n, X0, T2, T1, live);
                a_.zext(RAX_, T1, n);
                return true;
            }
            case 0xC0: case 0xC1: {                                                         // XADD
                if (n < 4 || !d.mem()) return false;
                int p = flat(addr(d), T0);
                a_.mv(T2, kGpr[d.reg]);
                a_.amo(0, T1, p, T2, n);
                if (live) alu(ADD, n, X0, T1, T2, live);
                a_.zext(kGpr[d.reg], T1, n);
                return true;
            }
            case 0xB8:
                if (!d.f3 || d.size == 2) return false;
                { int x = rd_rm(d, d.size, T1, m); a_.zext(T1, x, d.size); }
                popcount(T1);
                if (live) { a_.seqz(T2, T1); a_.slli(T2, T2, 1); write_flags(T2); }
                a_.mv(kGpr[d.reg], T1); return true;
            case 0xBC: case 0xBD: {                                                         // BSF/TZCNT, BSR/LZCNT
                if (d.size == 2) return false;
                if (live & ~(fZ | (d.f3 ? fC : 0))) return false;
                int x = rd_rm(d, d.size, T1, m);
                int bits = 8 * d.size;
                a_.zext(T2, x, d.size);
                auto zero = a_.new_label(), done = a_.new_label();
                if (live && !d.f3) { a_.seqz(T3, T2); a_.slli(T3, T3, 1); write_flags(T3); }
                a_.beqz(T2, zero);
                if (o == 0xBC) count_trailing(T2);
                else {
                    count_leading(T2);
                    if (d.f3) { if (bits == 32) a_.addi(T2, T2, -32); }
                    else { a_.li(T5, 63); a_.sub(T2, T5, T2); }
                }
                if (live && d.f3) { a_.seqz(T3, T2); a_.slli(T3, T3, 1); write_flags(T3); }
                a_.mv(kGpr[d.reg], T2);
                a_.j(done);
                a_.bind(zero);
                if (d.f3) { a_.li(kGpr[d.reg], static_cast<uint64_t>(bits)); if (live) { a_.li(T3, fC); write_flags(T3); } }
                a_.bind(done);                                                              // BSF/BSR of 0: destination unchanged
                return true;
            }
            default: return false;
        }
    }

    // ------------------------------------------------------------------ SSE / AVX
    // Result rule: legacy SSE keeps bits 255:128 of the destination, VEX.128 clears them.
    void finish_vex(const Insn& d, int dst) { if (d.vex && !d.vL) { vcfg(32, 64); a_.vvi(0x0E, dst, VZ, 2); } }

    // register or memory vector operand of `bytes`
    int vrm(const Insn& d, unsigned bytes, int tmp) {
        if (!d.mem()) return yv(d.rm);
        int p = flat(addr(d), T0);
        vcfg(bytes, 8); a_.vload(tmp, p, 8); after_load();
        return tmp;
    }
    void to_f(int f, int v, bool dbl) { fp_ = true; vcfg(16, dbl ? 64 : 32); a_.vfmv_fs(f, v); }
    // scalar FP source: xmm/m32/m64 -> f register
    void frm(const Insn& d, int f, bool dbl) {
        fp_ = true;
        if (d.mem()) { Addr p = addr(d); ld(T1, p, dbl ? 8 : 4, true); a_.fp(0x1E, dbl, 0, f, T1, 0); }
        else to_f(f, yv(d.rm), dbl);
    }
    // write f to element 0 of dst; other elements come from src1 (VEX) or stay (SSE)
    void put_scalar(const Insn& d, int f, bool dbl) {
        int dst = yv(d.reg);
        if (d.vex && d.vvvv != d.reg) { vcfg(16, 64); a_.vmv_vv(dst, yv(d.vvvv)); }
        set_elt0(dst, f, dbl);
        finish_vex(d, dst);
    }
    void set_elt0(int dst, int f, bool dbl) { vcfg(16, dbl ? 64 : 32); a_.vfmv_sf(dst, f); }

    bool simd(const Insn& d, uint8_t live) {
        uint8_t o = d.opc;
        unsigned w = d.vL ? 32 : 16;
        int dst = yv(d.reg), s1 = d.vex ? yv(d.vvvv) : dst;
        enum { NP, P66, F3, F2 } pp = d.f3 ? F3 : d.f2 ? F2 : d.p66 ? P66 : NP;
        saw_simd_ = true;
        auto vv = [&](uint32_t f6, unsigned sew, bool swap = false) {                       // dst = s1 op rm
            int b = vrm(d, w, 1);
            vcfg(w, sew);
            if (swap) a_.vvv(f6, dst, b, s1); else a_.vvv(f6, dst, s1, b);
            finish_vex(d, dst); return true;
        };
        auto cmp = [&](uint32_t f6, unsigned sew, bool swap) {                              // all-ones where true
            int b = vrm(d, w, 1);
            vcfg(w, sew);
            if (swap) a_.vvv(f6, 0, b, s1); else a_.vvv(f6, 0, s1, b);
            a_.vmv_vi(2, 0); a_.vop(0x17, 3, dst, 2, -1, false);
            finish_vex(d, dst); return true;
        };
        auto mov_load = [&](unsigned bytes) {
            if (d.mem()) { int p = flat(addr(d), T0); vcfg(bytes, 8); a_.vload(dst, p, 8); after_load(); }
            else { vcfg(bytes, 64); a_.vmv_vv(dst, yv(d.rm)); }
            finish_vex(d, dst); return true;
        };
        auto mov_store = [&](unsigned bytes) {
            if (d.mem()) { int p = flat(addr(d), T0); before_store(); vcfg(bytes, 8); a_.vstore(dst, p, 8); }
            else { vcfg(bytes, 64); a_.vmv_vv(yv(d.rm), dst); finish_vex(d, yv(d.rm)); }
            return true;
        };
        auto shift_imm = [&](unsigned sew) {
            int g = d.reg & 7, sd = d.vex ? yv(d.vvvv) : yv(d.rm), ss = yv(d.rm);
            unsigned k = static_cast<unsigned>(d.imm) & 255;
            if (d.mem()) return false;
            if (sew == 64 && (g == 3 || g == 7)) {                                          // byte shifts, per 128-bit lane
                if (w == 32) return false;
                vcfg(16, 8);
                if (k > 15) { a_.vmv_vi(sd, 0); }
                else if (g == 3) { a_.vvi(0x0F, 1, ss, static_cast<int>(k)); vcfg(16, 64); a_.vmv_vv(sd, 1); }
                else { a_.vmv_vi(1, 0); a_.vvi(0x0E, 1, ss, static_cast<int>(k)); vcfg(16, 64); a_.vmv_vv(sd, 1); }
                if (g == 3 && k > 0 && k <= 15) mask_low(sd, 16 - k);
            } else {
                if (g != 2 && g != 4 && g != 6) return false;
                if (sew == 64 && g == 4) return false;
                vcfg(w, sew);
                if (g == 4) { if (k >= sew) k = sew - 1; }
                else if (k >= sew) { a_.vmv_vi(sd, 0); finish_vex(d, sd); return true; }
                uint32_t f6 = g == 2 ? 0x28 : g == 4 ? 0x29 : 0x25;
                if (k < 32) a_.vvi(f6, sd, ss, static_cast<int>(k)); else { a_.li(T1, k); a_.vvx(f6, sd, ss, T1); }
            }
            finish_vex(d, sd); return true;
        };
        auto shift_reg = [&](uint32_t f6, unsigned sew) {                                   // count = low 64 bits of rm
            int b = vrm(d, 16, 1);
            vcfg(16, 64); a_.vmv_xs(T1, b);
            auto big = a_.new_label(), done = a_.new_label();
            a_.li(T2, sew);
            a_.branch(7, T1, T2, big);
            vcfg_reset(); vcfg(w, sew); a_.vvx(f6, dst, s1, T1); a_.j(done);
            a_.bind(big); vcfg_reset(); vcfg(w, sew);
            if (f6 == 0x29) a_.vvi(f6, dst, s1, static_cast<int>(sew) - 1); else a_.vmv_vi(dst, 0);
            a_.bind(done); vcfg_reset();
            finish_vex(d, dst); return true;
        };
        auto unpack = [&](unsigned sew, bool high) {                                        // 128-bit interleave
            if (w == 32) return false;
            int b = vrm(d, 16, 1);
            if (b != 1) { vcfg(16, 64); a_.vmv_vv(1, b); }
            vcfg(16, 64); a_.vmv_vv(2, s1);
            if (high) { a_.vvi(0x0F, 1, 1, 1); a_.vvi(0x0F, 2, 2, 1); }                     // work on the high halves
            a_.vmv_xs(T1, 2); a_.vmv_xs(T2, 1);
            spread(T1, sew); spread(T2, sew);
            return unpack_finish(d, sew);
        };
        if (d.map == 1) switch (o) {
            case 0x10: case 0x11: {
                bool store = o == 0x11;
                if (pp == NP || pp == P66) return store ? mov_store(w) : mov_load(w);
                bool dbl = pp == F2;
                if (d.mem()) {
                    Addr p = addr(d);
                    if (store) { vcfg(16, dbl ? 64 : 32); a_.vmv_xs(T1, dst); st(T1, p, dbl ? 8 : 4); return true; }
                    ld(T1, p, dbl ? 8 : 4); vcfg(16, 64); a_.vmv_vi(dst, 0); a_.vmv_sx(dst, T1); finish_vex(d, dst); return true;
                }
                int to = store ? yv(d.rm) : dst, from = store ? dst : yv(d.rm);
                vcfg(16, dbl ? 64 : 32); a_.vmv_xs(T1, from);
                if (d.vex && yv(d.vvvv) != to) { vcfg(16, 64); a_.vmv_vv(to, yv(d.vvvv)); }
                vcfg(16, dbl ? 64 : 32); a_.vmv_sx(to, T1); finish_vex(d, to); return true;
            }
            case 0x12: case 0x13: case 0x16: case 0x17: {                                   // MOVLPS/D, MOVHPS/D, MOVHLPS, MOVLHPS
                if (pp == F2 && o == 0x12 && w == 16) {                                     // MOVDDUP
                    if (d.mem()) ld(T1, addr(d), 8); else { vcfg(16, 64); a_.vmv_xs(T1, yv(d.rm)); }
                    vcfg(16, 64); a_.vmv_vx(dst, T1); finish_vex(d, dst); return true;
                }
                if (pp == F3 || pp == F2) return false;
                bool hi = o >= 0x16;
                if (o & 1) {
                    if (!d.mem()) return false;
                    vcfg(16, 64);
                    if (hi) { a_.vvi(0x0F, 1, dst, 1); a_.vmv_xs(T1, 1); } else a_.vmv_xs(T1, dst);
                    st(T1, addr(d), 8); return true;
                }
                if (d.mem()) ld(T1, addr(d), 8);
                else { vcfg(16, 64); if (!hi) { a_.vvi(0x0F, 1, yv(d.rm), 1); a_.vmv_xs(T1, 1); } else a_.vmv_xs(T1, yv(d.rm)); }
                vcfg(16, 64);
                if (s1 != dst) a_.vmv_vv(dst, s1);
                if (hi) { a_.vmv_vx(1, T1); a_.vvi(0x0E, dst, 1, 1); } else a_.vmv_sx(dst, T1);
                finish_vex(d, dst); return true;
            }
            case 0x14: if (pp == P66) return unpack(64, false); if (pp == NP) return unpack(32, false); return false;
            case 0x15: if (pp == P66) return unpack(64, true); if (pp == NP) return unpack(32, true); return false;
            case 0x28: return mov_load(w);
            case 0x29: case 0x2B: return mov_store(w);
            case 0x6F: if (pp == NP) return false; return mov_load(w);
            case 0x7F: if (pp == NP) return false; return mov_store(w);
            case 0xE7: if (pp != P66) return false; return mov_store(w);
            case 0x2A: {                                                                    // CVTSI2SS/SD
                if (pp != F3 && pp != F2) return false;
                fp_ = true;
                int n = (d.rex & 8) ? 8 : 4; Addr m{};
                int x = rd_rm(d, n, T1, m, true);
                a_.sext(T1, x, n); a_.fp(0x1A, pp == F2, 7, 0, T1, 2);
                put_scalar(d, 0, pp == F2); return true;
            }
            case 0x2C: case 0x2D: {                                                         // CVT(T)SS/SD2SI
                if (pp != F3 && pp != F2) return false;
                int n = (d.rex & 8) ? 8 : 4;
                frm(d, 0, pp == F2);
                a_.fp(0x18, pp == F2, o == 0x2C ? 1 : 7, T1, 0, 2);
                auto good = a_.new_label();                                                 // out of range or NaN -> 0x80..0
                if (n == 8) { a_.li(T2, 0x7FFFFFFFFFFFFFFFull); a_.bne(T1, T2, good); a_.addi(T1, T1, 1); }
                else { a_.sext(T2, T1, 4); a_.beq(T1, T2, good); a_.li(T1, 0x80000000ull); }
                a_.bind(good);
                a_.zext(kGpr[d.reg], T1, n); return true;
            }
            case 0x2E: case 0x2F: {                                                         // UCOMISS/SD, COMISS/SD
                if (pp != NP && pp != P66) return false;
                bool dbl = pp == P66;
                to_f(0, dst, dbl); frm(d, 1, dbl);
                if (!live) return true;
                a_.fp(0x14, dbl, 2, T1, 0, 0); a_.fp(0x14, dbl, 2, T2, 1, 1); a_.and_(T1, T1, T2);   // ordered?
                a_.fp(0x14, dbl, 2, T2, 0, 1); a_.fp(0x14, dbl, 1, T3, 0, 1);
                a_.slli(T2, T2, 1); a_.slli(T3, T3, 2); a_.or_(T2, T2, T3);
                a_.xori(T1, T1, 1); a_.sub(T1, X0, T1); a_.andi(T1, T1, fZ | fP | fC);
                a_.or_(T1, T1, T2); write_flags(T1); return true;
            }
            case 0x51: case 0x58: case 0x59: case 0x5C: case 0x5D: case 0x5E: case 0x5F: {
                fp_ = true;
                bool dbl = pp == P66 || pp == F2;
                if (pp == F3 || pp == F2) {
                    frm(d, 1, dbl);
                    if (o != 0x51) to_f(0, s1, dbl);
                    switch (o) {
                        case 0x51: a_.fp(0x0B, dbl, 7, 0, 1, 0); break;
                        case 0x58: a_.fp(0x00, dbl, 7, 0, 0, 1); break;
                        case 0x59: a_.fp(0x02, dbl, 7, 0, 0, 1); break;
                        case 0x5C: a_.fp(0x01, dbl, 7, 0, 0, 1); break;
                        case 0x5E: a_.fp(0x03, dbl, 7, 0, 0, 1); break;
                        default: {                                                          // MIN/MAX: second operand unless strictly less/greater
                            auto keep = a_.new_label();
                            if (o == 0x5D) a_.fp(0x14, dbl, 1, T1, 0, 1); else a_.fp(0x14, dbl, 1, T1, 1, 0);
                            a_.bnez(T1, keep); a_.fp(0x04, dbl, 0, 0, 1, 1); a_.bind(keep);
                        }
                    }
                    put_scalar(d, 0, dbl); return true;
                }
                int b = vrm(d, w, 1);
                vcfg(w, dbl ? 64 : 32);
                switch (o) {
                    case 0x51: a_.vop(0x13, 1, dst, b, 0); break;
                    case 0x58: a_.vfv(0x00, dst, s1, b); break;
                    case 0x59: a_.vfv(0x24, dst, s1, b); break;
                    case 0x5C: a_.vfv(0x02, dst, s1, b); break;
                    case 0x5E: a_.vfv(0x20, dst, s1, b); break;
                    default:
                        if (o == 0x5D) a_.vfv(0x1B, 0, s1, b); else a_.vfv(0x1B, 0, b, s1);
                        a_.vop(0x17, 0, dst, b, s1, false); break;
                }
                finish_vex(d, dst); return true;
            }
            case 0x54: case 0xDB: return vv(0x09, 64);
            case 0x56: case 0xEB: return vv(0x0A, 64);
            case 0x57: case 0xEF:
                if (!d.mem() && s1 == yv(d.rm)) { vcfg(d.vex ? 32 : 16, 64); a_.vmv_vi(dst, 0); return true; }
                return vv(0x0B, 64);
            case 0x55: case 0xDF: {                                                         // dst = ~s1 & rm
                int b = vrm(d, w, 1);
                vcfg(w, 64); a_.vvi(0x0B, 2, s1, -1); a_.vvv(0x09, dst, 2, b); finish_vex(d, dst); return true;
            }
            case 0x5A:                                                                      // CVTSS2SD, CVTSD2SS
                if (pp != F3 && pp != F2) return false;
                frm(d, 1, pp == F2);
                a_.fp(0x08, pp == F3, 7, 0, 1, pp == F2 ? 1 : 0);
                put_scalar(d, 0, pp == F3); return true;
            case 0x5B:
                if (pp == F2) return false;
                { int b = vrm(d, w, 1); fp_ = true; vcfg(w, 32);
                  if (pp == NP) a_.vop(0x12, 1, dst, b, 3);
                  else return false;
                  finish_vex(d, dst); return true; }
            case 0x60: return pp == P66 && unpack(8, false);
            case 0x61: return pp == P66 && unpack(16, false);
            case 0x62: return pp == P66 && unpack(32, false);
            case 0x68: return pp == P66 && unpack(8, true);
            case 0x69: return pp == P66 && unpack(16, true);
            case 0x6A: return pp == P66 && unpack(32, true);
            case 0x6C: return pp == P66 && unpack(64, false);
            case 0x6D: return pp == P66 && unpack(64, true);
            case 0x64: case 0x65: case 0x66: return pp == P66 && cmp(0x1B, 8u << (o - 0x64), true);
            case 0x74: case 0x75: case 0x76: return pp == P66 && cmp(0x18, 8u << (o - 0x74), false);
            case 0x6E: {
                if (pp != P66) return false;
                int n = (d.rex & 8) ? 8 : 4; Addr m{}; int x = rd_rm(d, n, T1, m);
                a_.zext(T1, x, n); vcfg(16, 64); a_.vmv_vi(dst, 0); a_.vmv_sx(dst, T1); finish_vex(d, dst); return true;
            }
            case 0x7E:
                if (pp == F3) {
                    if (d.mem()) ld(T1, addr(d), 8); else { vcfg(16, 64); a_.vmv_xs(T1, yv(d.rm)); }
                    vcfg(16, 64); a_.vmv_vi(dst, 0); a_.vmv_sx(dst, T1); finish_vex(d, dst); return true;
                }
                if (pp != P66) return false;
                { int n = (d.rex & 8) ? 8 : 4; vcfg(16, 64); a_.vmv_xs(T1, dst); Addr p{}; if (d.mem()) p = addr(d); else if (n == 4) a_.zext(T1, T1, 4); wr_rm(d, n, T1, p); return true; }
            case 0xD6:
                if (pp != P66) return false;
                vcfg(16, 64); a_.vmv_xs(T1, dst);
                if (d.mem()) st(T1, addr(d), 8); else { a_.vmv_vi(yv(d.rm), 0); a_.vmv_sx(yv(d.rm), T1); finish_vex(d, yv(d.rm)); }
                return true;
            case 0x70: {                                                                    // PSHUFD
                if (pp != P66) return false;
                int b = vrm(d, w, 1);
                if (w == 32) {                                                              // the same shuffle in both lanes
                    uint64_t ix[2];
                    for (unsigned h = 0; h < 2; ++h) ix[h] = (static_cast<uint64_t>(d.imm) >> (4 * h) & 3) | (static_cast<uint64_t>(d.imm) >> (4 * h + 2) & 3) << 32;
                    vcfg(32, 64);
                    a_.li(T1, ix[1] + 0x400000004ull); a_.vmv_vx(2, T1); a_.li(T1, ix[0] + 0x400000004ull); a_.vmv_vx(3, T1); a_.vvi(0x0E, 3, 2, 3);
                    a_.vsetivli(2, 64); vcfg_reset(); a_.li(T1, ix[1]); a_.vmv_vx(3, T1); a_.li(T1, ix[0]); a_.vmv_sx(3, T1);
                    vcfg(32, 32); a_.vvv(0x0C, 2, b, 3); a_.vmv_vv(dst, 2); return true;    // vrgather.vv
                }
                shuffle32(d, b, -1, static_cast<unsigned>(d.imm)); finish_vex(d, dst); return true;
            }
            case 0xC6:
                if (w == 32) return false;
                { int b = vrm(d, 16, 1);
                  if (pp == NP) { shuffle32(d, s1, b, static_cast<unsigned>(d.imm)); finish_vex(d, dst); return true; }
                  if (pp != P66) return false;
                  vcfg(16, 64);
                  elt64(T1, s1, d.imm & 1); elt64(T2, b, d.imm >> 1 & 1); a_.vmv_vx(1, T2); a_.vmv_vx(dst, T1); a_.vvi(0x0E, dst, 1, 1);
                  finish_vex(d, dst); return true; }
            case 0xC4: if (pp != P66) return false; insert(d, dst, s1, 16); return true;     // PINSRW
            case 0xC5: if (pp != P66 || d.mem()) return false; extract(d, yv(d.rm), 16, d.reg); return true;   // PEXTRW
            case 0x71: return pp == P66 && shift_imm(16);
            case 0x72: return pp == P66 && shift_imm(32);
            case 0x73: return pp == P66 && shift_imm(64);
            case 0xD1: case 0xD2: case 0xD3: return pp == P66 && shift_reg(0x28, 16u << (o - 0xD1));
            case 0xE1: case 0xE2: return pp == P66 && shift_reg(0x29, 16u << (o - 0xE1));
            case 0xF1: case 0xF2: case 0xF3: return pp == P66 && shift_reg(0x25, 16u << (o - 0xF1));
            case 0x77: vcfg(32, 64); if (d.vL) { for (int k = 0; k < 16; ++k) a_.vmv_vi(yv(k), 0); } else for (int k = 0; k < 16; ++k) a_.vvi(0x0E, yv(k), VZ, 2); return d.vex;
            case 0xD4: return pp == P66 && vv(0x00, 64);
            case 0xFC: case 0xFD: case 0xFE: return pp == P66 && vv(0x00, 8u << (o - 0xFC));
            case 0xF8: case 0xF9: case 0xFA: case 0xFB: return pp == P66 && vv(0x02, 8u << (o - 0xF8));
            case 0xD5: return pp == P66 && mullo(d, 16, w, s1);
            case 0xF4: {                                                                    // PMULUDQ
                if (pp != P66) return false;
                int b = vrm(d, w, 1);
                a_.li(T1, 0xFFFFFFFFull); vcfg(w, 64);
                a_.vvx(0x09, 1, b, T1); a_.vvx(0x09, 2, s1, T1); a_.vop(0x25, 2, dst, 2, 1); finish_vex(d, dst); return true;
            }
            case 0xDA: return pp == P66 && vv(0x04, 8);
            case 0xDE: return pp == P66 && vv(0x06, 8);
            case 0xEA: return pp == P66 && vv(0x05, 16);
            case 0xEE: return pp == P66 && vv(0x07, 16);
            case 0xD7: {                                                                    // PMOVMSKB
                if (pp != P66 || d.mem()) return false;
                vcfg(w, 8); a_.vvx(0x1B, 0, yv(d.rm), X0);           // sign bit -> mask
                vcfg(16, w == 32 ? 32 : 16); a_.vmv_xs(T1, 0); a_.zext(kGpr[d.reg], T1, w == 32 ? 4 : 2); return true;
            }
            default: return false;
        }
        if (d.map == 2 && pp == P66) switch (o) {
            case 0x20: case 0x21: case 0x22: case 0x23: case 0x24: case 0x25:               // PMOVSX
            case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: {             // PMOVZX
                static constexpr uint8_t from[6] = {8, 8, 8, 16, 16, 32}, to[6] = {16, 32, 64, 32, 64, 64};
                unsigned f = from[o & 7], t = to[o & 7], ratio = t / f, half = w / ratio;   // bytes read
                if (d.mem()) { int p = flat(addr(d), T0); vcfg(half, 8); a_.vload(1, p, 8); after_load(); }
                else { vcfg(16, 64); a_.vmv_vv(1, yv(d.rm)); }
                int x = ratio == 2 ? 6 : ratio == 4 ? 4 : 2;                                // vzext.vf2/4/8; +1 = vsext
                vcfg(w, t); a_.vop(0x12, 2, dst, 1, x + (o < 0x30 ? 1 : 0)); finish_vex(d, dst); return true;
            }
            case 0x38: return vv(0x05, 8);
            case 0x39: return vv(0x05, 32);
            case 0x3A: return vv(0x04, 16);
            case 0x3B: return vv(0x04, 32);
            case 0x3C: return vv(0x07, 8);
            case 0x3D: return vv(0x07, 32);
            case 0x3E: return vv(0x06, 16);
            case 0x3F: return vv(0x06, 32);
            case 0x29: return cmp(0x18, 64, false);
            case 0x37: return cmp(0x1B, 64, true);
            case 0x40: return mullo(d, 32, w, s1);
            case 0x58: case 0x59: case 0x78: case 0x79: case 0x18: case 0x19: {             // VPBROADCASTx, VBROADCASTSx
                if (!d.vex) return false;
                unsigned sew = o == 0x58 || o == 0x18 ? 32 : o == 0x59 || o == 0x19 ? 64 : o == 0x78 ? 8 : 16;
                if (d.mem()) ld(T1, addr(d), static_cast<int>(sew / 8)); else { vcfg(16, sew); a_.vmv_xs(T1, yv(d.rm)); }
                vcfg(w, sew); a_.vmv_vx(dst, T1); finish_vex(d, dst); return true;
            }
            default: return false;
        }
        if (d.map == 3 && pp == P66) switch (o) {
            case 0x02: case 0x0C: case 0x0D: case 0x0E: {                                   // VPBLENDD, BLENDPS, BLENDPD, PBLENDW
                unsigned es = o == 0x0D ? 64 : o == 0x0E ? 16 : 32;
                uint64_t mask = static_cast<uint64_t>(d.imm) & 255;
                if (o == 0x0E && w == 32) mask |= mask << 8;
                int b = vrm(d, w, 1);
                a_.li(T1, mask); vcfg(16, 64); a_.vmv_sx(0, T1);
                vcfg(w, es); a_.vop(0x17, 0, dst, s1, b, false); finish_vex(d, dst); return true;
            }
            case 0x14: case 0x16: {                                                         // PEXTRB, PEXTRD/Q
                unsigned es = o == 0x14 ? 8 : (d.rex & 8) ? 64 : 32;
                extract(d, dst, es, d.rm); return true;
            }
            case 0x20: case 0x22: {                                                         // PINSRB, PINSRD/Q
                unsigned es = o == 0x20 ? 8 : (d.rex & 8) ? 64 : 32;
                insert(d, dst, s1, es); return true;
            }
            case 0x21: {                                                                    // INSERTPS
                unsigned from = d.mem() ? 0 : d.imm >> 6 & 3, to = d.imm >> 4 & 3, zero = d.imm & 15;
                if (d.mem()) ld(T1, addr(d), 4); else { vcfg(16, 32); a_.vvi(0x0F, 1, yv(d.rm), static_cast<int>(from)); a_.vmv_xs(T1, 1); }
                put_elt(dst, s1, 32, to, T1);
                for (unsigned k = 0; k < 4; ++k) if (zero >> k & 1) put_elt(dst, dst, 32, k, X0);
                finish_vex(d, dst); return true;
            }
            case 0x0F: {                                                                    // PALIGNR
                if (w == 32) return false;
                int b = vrm(d, 16, 1); int k = static_cast<int>(d.imm & 255);
                if (k > 15) return false;
                vcfg(16, 8); a_.vvi(0x0F, 2, b, k); a_.vmv_vv(3, s1);
                if (k) a_.vvi(0x0E, 2, 3, 16 - k);
                vcfg(16, 64); a_.vmv_vv(dst, 2); finish_vex(d, dst); return true;
            }
            default: break;
        }
        if (d.map == 3 && pp == P66 && d.vex) switch (o) {
            case 0x39: case 0x19: {                                                         // VEXTRACTI128
                vcfg(32, 64);
                if (d.imm & 1) a_.vvi(0x0F, 1, dst, 2); else a_.vmv_vv(1, dst);
                if (d.mem()) { int p = flat(addr(d), T0); before_store(); vcfg(16, 8); a_.vstore(1, p, 8); return true; }
                vcfg(32, 64); a_.vmv_vi(yv(d.rm), 0); vcfg(16, 64); a_.vmv_vv(yv(d.rm), 1); return true;
            }
            case 0x38: case 0x18: {                                                         // VINSERTI128
                int b = vrm(d, 16, 1);
                if (b != 1) { vcfg(16, 64); a_.vmv_vv(1, b); }
                vcfg(32, 64);
                if (dst != s1) a_.vmv_vv(dst, s1);
                if (d.imm & 1) a_.vvi(0x0E, dst, 1, 2); else { vcfg(16, 64); a_.vmv_vv(dst, 1); }
                return true;
            }
            default: return false;
        }
        return false;
    }
    void put_elt(int dst, int src, unsigned es, unsigned k, int v) {                        // dst = src with element k = v
        vcfg(16, 64);
        if (dst != src) a_.vmv_vv(dst, src);
        if (!k) { vcfg(16, es); a_.vmv_sx(dst, v); return; }
        vcfg(16, es); a_.vmv_vx(1, v);
        a_.vsetivli(k + 1, es); vcfg_reset(); a_.vvi(0x0E, dst, 1, static_cast<int>(k));
    }
    void insert(const Insn& d, int dst, int src, unsigned es) {
        int n = static_cast<int>(es / 8), v;
        if (d.mem()) { ld(T1, addr(d), n); v = T1; } else v = kGpr[d.rm];
        put_elt(dst, src, es, static_cast<unsigned>(d.imm) & (128 / es - 1), v);
        finish_vex(d, dst);
    }
    void extract(const Insn& d, int src, unsigned es, int gpr) {
        int k = static_cast<int>(d.imm & (128 / es - 1)), n = static_cast<int>(es / 8);
        vcfg(16, es);
        if (k) { a_.vvi(0x0F, 1, src, k); src = 1; }
        a_.vmv_xs(T1, src);
        if (d.mem()) st(T1, addr(d), n); else a_.zext(kGpr[gpr], T1, n);
    }
    bool mullo(const Insn& d, unsigned sew, unsigned w, int s1) {
        int b = vrm(d, w, 1);
        vcfg(w, sew); a_.vop(0x25, 2, yv(d.reg), s1, b); finish_vex(d, yv(d.reg)); return true;
    }
    void elt64(int r, int v, int64_t idx) { if (idx) { a_.vvi(0x0F, 3, v, 1); a_.vmv_xs(r, 3); } else a_.vmv_xs(r, v); }
    // keep the low `n` bytes of the 128-bit register v, clear the rest
    void mask_low(int v, unsigned n) {
        uint64_t lo = n >= 8 ? ~0ull : (1ull << (8 * n)) - 1, hi = n <= 8 ? 0 : n >= 16 ? ~0ull : (1ull << (8 * (n - 8))) - 1;
        vcfg(16, 64);
        a_.li(T1, hi); a_.li(T2, lo); a_.vmv_vx(2, T1); a_.vmv_sx(2, T2); a_.vvv(0x09, v, v, 2);
    }
    // dst.dword[i] = (i < 2 || b < 0 ? a : b).dword[imm >> 2i & 3], built in two scalar halves
    void shuffle32(const Insn& d, int a, int b, unsigned imm) {
        vcfg(16, 64);
        auto pick = [&](int out, int v, unsigned sel) {                                     // 32-bit element, zero-extended
            elt64(out, v, sel >> 1);
            if (sel & 1) a_.srli(out, out, 32); else a_.zext(out, out, 4);
        };
        int hi = b < 0 ? a : b;
        pick(T1, a, imm & 3); pick(T3, a, imm >> 2 & 3); a_.slli(T3, T3, 32); a_.or_(T1, T1, T3);
        pick(T2, hi, imm >> 4 & 3); pick(T3, hi, imm >> 6 & 3); a_.slli(T3, T3, 32); a_.or_(T2, T2, T3);
        int dst = yv(d.reg);
        a_.vmv_vx(1, T2); a_.vmv_vx(dst, T1); a_.vvi(0x0E, dst, 1, 1);
    }
    // Interleave: the 64 bits in r become 128 bits with a gap after every element (low half in r, high half in r2).
    void spread(int r, unsigned sew) {
        int r2 = r == T1 ? T3 : T4;
        a_.mv(r2, r);
        if (sew == 64) return;
        a_.srli(r2, r, 32); a_.zext(r, r, 4);
        for (int q : {r, r2}) {
            if (sew <= 16) { a_.slli(T5, q, 16); a_.or_(q, q, T5); a_.li(T6, 0x0000FFFF0000FFFFull); a_.and_(q, q, T6); }
            if (sew == 8) { a_.slli(T5, q, 8); a_.or_(q, q, T5); a_.li(T6, 0x00FF00FF00FF00FFull); a_.and_(q, q, T6); }
        }
        vcfg_reset();
    }
    bool unpack_finish(const Insn& d, unsigned sew) {
        int dst = yv(d.reg);
        if (sew != 64) {
            a_.slli(T2, T2, static_cast<int>(sew)); a_.slli(T4, T4, static_cast<int>(sew));
            a_.or_(T1, T1, T2); a_.or_(T3, T3, T4);
        } else a_.mv(T3, T2);
        vcfg(16, 64); a_.vmv_vx(1, T3); a_.vmv_vx(dst, T1); a_.vvi(0x0E, dst, 1, 1);
        finish_vex(d, dst); return true;
    }
};

} // namespace omnibus::compiler
