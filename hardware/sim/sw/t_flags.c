// X-Omnibus flag ops against a plain-C model: every op, size and carry option, random and edge operands.
#include "omni.h"
#define STR(x) #x
#define XO(f3, f7, a, b) ({ uint64_t r_; __asm__ volatile(".insn r 0x0B, " STR(f3) ", " STR(f7) ", %0, %1, %2" \
    : "=r"(r_) : "r"(a), "r"(b)); r_; })
#define SETCC(n) ({ uint64_t r_; __asm__ volatile(".insn r 0x0B, 5, 0, %0, x0, x" STR(n) : "=r"(r_)); r_; })
typedef unsigned __int128 u128;
enum { SF = 1, ZF = 2, CF = 4, OF = 8, PF = 16 };
static int parity(uint64_t r) { r ^= r >> 4; r ^= r >> 2; r ^= r >> 1; return r & 1; }
static uint64_t seed = 0x1234567;
static uint64_t val(void) {
    static const uint64_t e[] = {0, 1, 0x7F, 0x80, 0xFF, 0x7FFF, 0x8000, 0xFFFF, 0x7FFFFFFF, 0x80000000ull, 0xFFFFFFFFull,
        0x7FFFFFFFFFFFFFFFull, 0x8000000000000000ull, 0xFFFFFFFFFFFFFFFFull};
    uint64_t r = rnd(&seed);
    return (r & 3) ? rnd(&seed) : e[(r >> 8) % 14];
}
static void model(int f3, int f7, uint64_t a, uint64_t b, unsigned fin, uint64_t *res, unsigned *fout) {
    int bits = 64 >> (f7 & 3);
    uint64_t m = bits == 64 ? ~0ull : (1ull << bits) - 1, r;
    a &= m; b &= m;
    unsigned c = 0, v = 0, arm = f7 >> 3 & 1, cin = (f7 >> 2 & 1) ? (fin & CF) != 0 : 0;
    if ((f7 >> 2 & 1) && arm && f3 == 1) cin = !cin;
    if (f3 == 0) { u128 t = (u128)a + b + cin; r = (uint64_t)t & m; c = (t >> bits) & 1; v = (~(a ^ b) & (a ^ r)) >> (bits - 1) & 1; }
    else if (f3 == 1) { r = (a - b - cin) & m; c = (u128)a < (u128)b + cin; v = ((a ^ b) & (a ^ r)) >> (bits - 1) & 1; c ^= arm; }
    else r = f3 == 2 ? a & b : f3 == 3 ? a | b : a ^ b;
    if (f3 < 2 && (f7 >> 4 & 1)) c = (fin & CF) != 0;
    *res = r;
    *fout = ((r >> (bits - 1) & 1) ? SF : 0) | (r ? 0 : ZF) | (c ? CF : 0) | (v ? OF : 0) | (parity(r) ? 0 : PF);
}
static void check(int f3, int f7, uint64_t a, uint64_t b, unsigned fin, uint64_t got) {
    uint64_t want; unsigned wf, gf = (unsigned)csr_read(0x7C1);
    model(f3, f7, a, b, fin, &want, &wf);
    if (got != want || gf != wf) {
        put_str("op "); put_hex(f3); put_str(" f7 "); put_hex(f7); put_str(" a "); put_hex(a); put_str(" b "); put_hex(b);
        put_str("\n got "); put_hex(got); put_str(" / "); put_hex(gf); put_str("\nwant "); put_hex(want); put_str(" / "); put_hex(wf); put_str("\n");
        finish(2);
    }
}
#define ONE(f3, f7) do { uint64_t a = val(), b = val(); unsigned fin = rnd(&seed) & 31; csr_write(0x7C1, fin); \
    uint64_t r = XO(f3, f7, a, b); check(f3, f7, a, b, fin, r); } while (0)
#define SIZES(f3, base) ONE(f3, base + 0); ONE(f3, base + 1); ONE(f3, base + 2); ONE(f3, base + 3)
#define CC(n, expr) do { if (SETCC(n) != (uint64_t)!!(expr)) { put_str("setcc " #n "\n"); finish(3); } } while (0)
int main(int hart) {
    if (hart) return 0;
    for (int i = 0; i < 60; ++i) {
        SIZES(0, 0); SIZES(1, 0); SIZES(2, 0); SIZES(3, 0); SIZES(4, 0);
        SIZES(0, 4); SIZES(1, 4);                      // adc, sbb
        SIZES(1, 8); SIZES(0, 12); SIZES(1, 12);       // ARM subs, adcs, sbcs
        SIZES(0, 16); SIZES(1, 16);                    // inc, dec
    }
    for (unsigned f = 0; f < 32; ++f) {
        csr_write(0x7C1, f);
        int s = f & SF, z = !!(f & ZF), c = !!(f & CF), o = !!(f & OF), p = f & PF; s = !!s;
        CC(0, o); CC(1, !o); CC(2, c); CC(3, !c); CC(4, z); CC(5, !z); CC(6, c || z); CC(7, !c && !z);
        CC(8, s); CC(9, !s); CC(10, p); CC(11, !p); CC(12, s != o); CC(13, s == o); CC(14, z || s != o); CC(15, !z && s == o);
        CC(16, z); CC(17, !z); CC(18, c); CC(19, !c); CC(20, s); CC(21, !s); CC(22, o); CC(23, !o);
        CC(24, c && !z); CC(25, !c || z); CC(26, s == o); CC(27, s != o); CC(28, !z && s == o); CC(29, z || s != o); CC(30, 1); CC(31, 1);
    }
    // back-to-back: flags must forward from one instruction to the next (128-bit add and subtract)
    for (int i = 0; i < 200; ++i) {
        uint64_t al = val(), ah = val(), bl = val(), bh = val(), lo, hi, sl, sh, t;
        __asm__ volatile(".insn r 0x0B,0,0,%0,%5,%7\n .insn r 0x0B,0,4,%1,%6,%8\n"
                         ".insn r 0x0B,1,0,%2,%5,%7\n .insn r 0x0B,1,4,%3,%6,%8\n .insn r 0x0B,5,0,%4,x0,x2\n"
            : "=&r"(lo), "=&r"(hi), "=&r"(sl), "=&r"(sh), "=&r"(t) : "r"(al), "r"(ah), "r"(bl), "r"(bh));
        u128 A = (u128)ah << 64 | al, B = (u128)bh << 64 | bl, S = A + B, D = A - B;
        CHECK(lo == (uint64_t)S && hi == (uint64_t)(S >> 64) && sl == (uint64_t)D && sh == (uint64_t)(D >> 64) && t == (A < B));
    }
    put_str("[PASS] X-Omnibus flags\n");
    return 0;
}
