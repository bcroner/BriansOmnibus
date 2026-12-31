#pragma once
// RV64 assembler with labels. Conditional branches start short and are widened to an inverted
// branch over a JAL only where the target turns out to be more than 4 KB away.
#include <array>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace omnibus::compiler {

enum Reg : uint8_t {
    X0 = 0, RA = 1, SP = 2, GP = 3,
    T0 = 5, T1 = 6, T2 = 7, T3 = 28, T4 = 29, T5 = 30, T6 = 31,
    FLAGS = 27   // packed guest flags when the X-Omnibus CSRs are not used
};

class Rv64Asm {
public:
    using Label = int;

    Label new_label() { labels_.push_back(-1); return static_cast<Label>(labels_.size()) - 1; }
    void bind(Label l) { labels_.at(static_cast<size_t>(l)) = static_cast<int>(items_.size()); }
    void word(uint32_t w) { items_.push_back({w, Kind::Plain, -1, false}); }

    // ---- formats
    void r(uint32_t op, uint32_t f3, uint32_t f7, int rd, int rs1, int rs2) {
        word(op | u(rd) << 7 | f3 << 12 | u(rs1) << 15 | u(rs2) << 20 | f7 << 25);
    }
    void i(uint32_t op, uint32_t f3, int rd, int rs1, int64_t imm) {
        if (imm < -2048 || imm > 2047) throw std::logic_error("imm12 out of range");
        word(op | u(rd) << 7 | f3 << 12 | u(rs1) << 15 | (static_cast<uint32_t>(imm) & 0xFFF) << 20);
    }
    void s(uint32_t f3, int rs2, int rs1, int64_t imm) {
        if (imm < -2048 || imm > 2047) throw std::logic_error("imm12 out of range");
        uint32_t m = static_cast<uint32_t>(imm) & 0xFFF;
        word(0x23 | (m & 31) << 7 | f3 << 12 | u(rs1) << 15 | u(rs2) << 20 | (m >> 5) << 25);
    }

    // ---- integer
    void addi(int d, int a, int64_t v) { i(0x13, 0, d, a, v); }
    void addiw(int d, int a, int64_t v) { i(0x1B, 0, d, a, v); }
    void mv(int d, int a) { if (d != a) addi(d, a, 0); }
    void andi(int d, int a, int64_t v) { i(0x13, 7, d, a, v); }
    void ori(int d, int a, int64_t v) { i(0x13, 6, d, a, v); }
    void xori(int d, int a, int64_t v) { i(0x13, 4, d, a, v); }
    void not_(int d, int a) { xori(d, a, -1); }
    void sltiu(int d, int a, int64_t v) { i(0x13, 3, d, a, v); }
    void seqz(int d, int a) { sltiu(d, a, 1); }
    void snez(int d, int a) { sltu(d, X0, a); }
    void slli(int d, int a, int n) { word(0x13 | u(d) << 7 | 1u << 12 | u(a) << 15 | u(n) << 20); }
    void srli(int d, int a, int n) { word(0x13 | u(d) << 7 | 5u << 12 | u(a) << 15 | u(n) << 20); }
    void srai(int d, int a, int n) { word(0x13 | u(d) << 7 | 5u << 12 | u(a) << 15 | u(n) << 20 | 1u << 30); }
    void add(int d, int a, int b) { r(0x33, 0, 0, d, a, b); }
    void sub(int d, int a, int b) { r(0x33, 0, 32, d, a, b); }
    void addw(int d, int a, int b) { r(0x3B, 0, 0, d, a, b); }
    void subw(int d, int a, int b) { r(0x3B, 0, 32, d, a, b); }
    void and_(int d, int a, int b) { r(0x33, 7, 0, d, a, b); }
    void or_(int d, int a, int b) { r(0x33, 6, 0, d, a, b); }
    void xor_(int d, int a, int b) { r(0x33, 4, 0, d, a, b); }
    void sll(int d, int a, int b) { r(0x33, 1, 0, d, a, b); }
    void srl(int d, int a, int b) { r(0x33, 5, 0, d, a, b); }
    void sra(int d, int a, int b) { r(0x33, 5, 32, d, a, b); }
    void slt(int d, int a, int b) { r(0x33, 2, 0, d, a, b); }
    void sltu(int d, int a, int b) { r(0x33, 3, 0, d, a, b); }
    void mul(int d, int a, int b) { r(0x33, 0, 1, d, a, b); }
    void mulh(int d, int a, int b) { r(0x33, 1, 1, d, a, b); }
    void mulhu(int d, int a, int b) { r(0x33, 3, 1, d, a, b); }
    void div(int d, int a, int b) { r(0x33, 4, 1, d, a, b); }
    void divu(int d, int a, int b) { r(0x33, 5, 1, d, a, b); }
    void rem(int d, int a, int b) { r(0x33, 6, 1, d, a, b); }
    void remu(int d, int a, int b) { r(0x33, 7, 1, d, a, b); }
    // zero- or sign-extend the low `bytes` bytes
    void zext(int d, int a, int bytes) {
        if (bytes == 8) { mv(d, a); return; }
        if (bytes == 1) { andi(d, a, 255); return; }
        slli(d, a, 64 - 8 * bytes); srli(d, d, 64 - 8 * bytes);
    }
    void sext(int d, int a, int bytes) {
        if (bytes == 8) { mv(d, a); return; }
        if (bytes == 4) { addiw(d, a, 0); return; }
        slli(d, a, 64 - 8 * bytes); srai(d, d, 64 - 8 * bytes);
    }
    void li(int d, uint64_t value) {
        auto v = static_cast<int64_t>(value);
        if (v >= -2048 && v <= 2047) { addi(d, X0, v); return; }
        if (v == static_cast<int32_t>(v)) {
            int64_t lo = sext12(v);
            word(0x37 | u(d) << 7 | static_cast<uint32_t>(static_cast<uint64_t>(v - lo) & 0xFFFFF000u));
            if (lo) addiw(d, d, lo);
            return;
        }
        int64_t lo = sext12(v);
        uint64_t hi = (static_cast<uint64_t>(v) - static_cast<uint64_t>(lo)) >> 12;
        int sh = 12;
        while (!(hi & 1)) { hi >>= 1; ++sh; }
        // hi has 64 - sh significant bits: sign-extend from there
        hi = static_cast<uint64_t>(static_cast<int64_t>(hi << sh) >> sh);
        li(d, hi);
        slli(d, d, sh);
        if (lo) addi(d, d, lo);
    }

    // ---- memory
    void load(int d, int base, int64_t off, int bytes, bool sign) {
        uint32_t f3 = bytes == 1 ? 0 : bytes == 2 ? 1 : bytes == 4 ? 2 : 3;
        i(0x03, (sign || bytes == 8) ? f3 : f3 | 4, d, base, off);
    }
    void store(int v, int base, int64_t off, int bytes) {
        s(bytes == 1 ? 0 : bytes == 2 ? 1 : bytes == 4 ? 2 : 3, v, base, off);
    }
    void ld(int d, int b, int64_t o) { load(d, b, o, 8, true); }
    void sd(int v, int b, int64_t o) { store(v, b, o, 8); }
    void amo(uint32_t f5, int d, int addr, int v, int bytes, uint32_t aqrl = 3) {
        r(0x2F, bytes == 4 ? 2 : 3, f5 << 2 | aqrl, d, addr, v);
    }
    void fence(uint32_t pred, uint32_t succ) { word(0x0F | succ << 20 | pred << 24); }

    // ---- control
    void ebreak() { word(0x00100073); }
    void csrw(uint32_t csr, int a) { word(0x73 | 1u << 12 | u(a) << 15 | csr << 20); }
    void csrwi(uint32_t csr, uint32_t v) { word(0x73 | 5u << 12 | v << 15 | csr << 20); }
    void csrr(int d, uint32_t csr) { word(0x73 | u(d) << 7 | 2u << 12 | csr << 20); }
    void jalr(int d, int a, int64_t off = 0) { i(0x67, 0, d, a, off); }
    void j(Label l) { jal(X0, l); }
    void jal(int d, Label l) { items_.push_back({0x6Fu | u(d) << 7, Kind::Jump, l, false}); }
    void branch(uint32_t f3, int a, int b, Label l) {
        items_.push_back({0x63u | f3 << 12 | u(a) << 15 | u(b) << 20, Kind::Branch, l, false});
    }
    void beq(int a, int b, Label l) { branch(0, a, b, l); }
    void bne(int a, int b, Label l) { branch(1, a, b, l); }
    void beqz(int a, Label l) { beq(a, X0, l); }
    void bnez(int a, Label l) { bne(a, X0, l); }

    // ---- X-Omnibus custom-0
    void xop(uint32_t f3, uint32_t f7, int d, int a, int b) { r(0x0B, f3, f7, d, a, b); }
    void xsetcc(int d, int cc) { r(0x0B, 5, 0, d, 0, cc); }

    // ---- RVV 1.0
    void vsetivli(uint32_t vl, uint32_t sew) {     // tu, mu
        uint32_t s = sew == 8 ? 0 : sew == 16 ? 1 : sew == 32 ? 2 : 3;
        word(0x57 | 7u << 12 | vl << 15 | (s << 3) << 20 | 3u << 30);
    }
    void vsetvli_x(int rs1, uint32_t sew) {
        uint32_t s = sew == 8 ? 0 : sew == 16 ? 1 : sew == 32 ? 2 : 3;
        word(0x57 | 7u << 12 | u(rs1) << 15 | (s << 3) << 20);
    }
    void vop(uint32_t f6, uint32_t f3, int vd, int vs2, int s1, bool vm = true) {
        word(0x57 | u(vd) << 7 | f3 << 12 | (u(s1) & 31) << 15 | u(vs2) << 20 | (vm ? 1u : 0u) << 25 | f6 << 26);
    }
    void vvv(uint32_t f6, int vd, int vs2, int vs1) { vop(f6, 0, vd, vs2, vs1); }
    void vvx(uint32_t f6, int vd, int vs2, int rs1) { vop(f6, 4, vd, vs2, rs1); }
    void vvi(uint32_t f6, int vd, int vs2, int imm) { vop(f6, 3, vd, vs2, imm); }
    void vfv(uint32_t f6, int vd, int vs2, int vs1) { vop(f6, 1, vd, vs2, vs1); }
    void vmv_vv(int vd, int vs) { vop(0x17, 0, vd, 0, vs); }
    void vmv_vx(int vd, int rs) { vop(0x17, 4, vd, 0, rs); }
    void vmv_vi(int vd, int imm) { vop(0x17, 3, vd, 0, imm); }
    void vmv_sx(int vd, int rs) { vop(0x10, 6, vd, 0, rs); }
    void vmv_xs(int rd, int vs) { vop(0x10, 2, rd, vs, 0); }
    void vfmv_fs(int fd, int vs) { vop(0x10, 1, fd, vs, 0); }
    void vfmv_sf(int vd, int fs) { vop(0x10, 5, vd, 0, fs); }
    void vload(int vd, int base, uint32_t ew) { word(0x07 | u(vd) << 7 | vw(ew) << 12 | u(base) << 15 | 1u << 25); }
    void vstore(int vs, int base, uint32_t ew) { word(0x27 | u(vs) << 7 | vw(ew) << 12 | u(base) << 15 | 1u << 25); }

    // ---- scalar FP (f0..f7 are scratch); fmt: 0 = single, 1 = double
    void fp(uint32_t f5, uint32_t fmt, uint32_t rm, int rd, int rs1, int rs2) {
        word(0x53 | u(rd) << 7 | rm << 12 | u(rs1) << 15 | u(rs2) << 20 | (f5 << 2 | fmt) << 25);
    }
    void fma(uint32_t op, uint32_t fmt, int rd, int a, int b, int c) {
        word(op | u(rd) << 7 | 7u << 12 | u(a) << 15 | u(b) << 20 | fmt << 25 | u(c) << 27);
    }

    struct Output {
        std::vector<uint32_t> code;
        std::vector<int64_t>  label_offset;        // bytes from the start, -1 if never bound
    };
    [[nodiscard]] Output finish() {
        std::vector<int64_t> at(items_.size() + 1);
        for (bool changed = true; changed;) {
            changed = false;
            int64_t pc = 0;
            for (size_t k = 0; k < items_.size(); ++k) { at[k] = pc; pc += items_[k].wide ? 8 : 4; }
            at[items_.size()] = pc;
            for (size_t k = 0; k < items_.size(); ++k) {
                Item& it = items_[k];
                if (it.kind != Kind::Branch || it.wide) continue;
                int64_t d = target(it, at) - at[k];
                if (d < -4096 || d > 4094) { it.wide = true; changed = true; }
            }
        }
        Output out;
        for (size_t k = 0; k < items_.size(); ++k) {
            const Item& it = items_[k];
            if (it.kind == Kind::Plain) { out.code.push_back(it.w); continue; }
            int64_t d = target(it, at) - at[k];
            if (it.kind == Kind::Branch && !it.wide) { out.code.push_back(it.w | benc(d)); continue; }
            if (it.kind == Kind::Branch) { out.code.push_back((it.w ^ 1u << 12) | benc(8)); out.code.push_back(0x6F | jenc(d - 4)); continue; }
            out.code.push_back(it.w | jenc(d));
        }
        for (int l : labels_) out.label_offset.push_back(l < 0 ? -1 : at[static_cast<size_t>(l)]);
        return out;
    }

private:
    enum class Kind : uint8_t { Plain, Branch, Jump };
    struct Item { uint32_t w; Kind kind; Label label; bool wide; };
    std::vector<Item> items_;
    std::vector<int>  labels_;

    static uint32_t u(int v) { return static_cast<uint32_t>(v); }
    static uint32_t vw(uint32_t ew) { return ew == 8 ? 0 : ew == 16 ? 5 : ew == 32 ? 6 : 7; }
    static int64_t sext12(int64_t v) { return static_cast<int64_t>(static_cast<uint64_t>(v) << 52) >> 52; }
    int64_t target(const Item& it, const std::vector<int64_t>& at) const {
        int l = labels_.at(static_cast<size_t>(it.label));
        if (l < 0) throw std::logic_error("jump to an unbound label");
        return at[static_cast<size_t>(l)];
    }
    static uint32_t benc(int64_t d) {
        auto o = static_cast<uint32_t>(d);
        return (o >> 11 & 1) << 7 | (o >> 1 & 15) << 8 | (o >> 5 & 63) << 25 | (o >> 12 & 1) << 31;
    }
    static uint32_t jenc(int64_t d) {
        if (d < -(1 << 20) || d >= (1 << 20)) throw std::runtime_error("translated code is larger than 1 MB");
        auto o = static_cast<uint32_t>(d);
        return (o >> 12 & 255) << 12 | (o >> 11 & 1) << 20 | (o >> 1 & 1023) << 21 | (o >> 20 & 1) << 31;
    }
};

} // namespace omnibus::compiler
