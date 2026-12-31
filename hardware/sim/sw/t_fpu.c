// Floating point and traps: disabled FP, bad rounding modes, interrupts during long operations,
// misaligned FP memory access, and stores to watched pages.
#include "omni.h"
static volatile uint64_t cause_seen, tval_seen, ticks;
static uint8_t page[4096] __attribute__((aligned(4096)));
static double v[8] __attribute__((aligned(64))), w[8] __attribute__((aligned(64)));
uint64_t trap(uint64_t cause, uint64_t epc, uint64_t tval, uint64_t *f) {
    (void)f;
    if (cause == (1ull << 63 | 7)) { ++ticks; REG64(0x2004000) = REG64(0x200BFF8) + 150 + (ticks * 37 & 63); return epc; }
    cause_seen = cause; tval_seen = tval;
    if (cause == 24) { SMC_TLB_CTRL = 0; return epc; }         // drop the watch, retry the store
    if (cause != 2) { put_str("[FAIL] trap "); put_hex(cause); put_str("\n"); finish(9); }
    return epc + 4;
}
#define TRAPS(insn) do { cause_seen = 0; __asm__ volatile(insn ::: "ft0", "ft1", "t0", "memory"); CHECK(cause_seen == 2); } while (0)
#define RUNS(insn)  do { cause_seen = 0; __asm__ volatile(insn ::: "ft0", "ft1", "t0", "memory"); CHECK(cause_seen == 0); } while (0)
#define FS(n) do { __asm__ volatile("csrc mstatus, %0" :: "r"(0x6000ul)); csr_set(mstatus, (n) << 13); } while (0)
int main(int hart) {
    if (hart) return 0;
    CHECK((csr_read(misa) & 0x28) == 0x28);
    RUNS("fmv.d.x ft0, x0");
    FS(0ul);
    TRAPS("fadd.d ft0, ft0, ft0"); TRAPS("fld ft0, 0(sp)"); TRAPS("fsd ft0, -8(sp)"); TRAPS("csrr t0, fcsr"); TRAPS("fmv.x.d t0, ft0");
    __asm__ volatile("vsetivli x0, 8, e64, m1, tu, mu"); TRAPS("vfadd.vv v1, v2, v3");
    FS(1ul); CHECK(!(csr_read(mstatus) >> 63) || (csr_read(mstatus) >> 9 & 3) == 3);
    RUNS("fmv.d.x ft0, x0"); CHECK((csr_read(mstatus) >> 13 & 3) == 3);         // now dirty
    __asm__ volatile("vsetivli x0, 8, e16, m1, tu, mu"); TRAPS("vfadd.vv v1, v2, v3");   // no half precision
    __asm__ volatile("vsetivli x0, 8, e64, m1, tu, mu"); RUNS("vfadd.vv v1, v2, v3");

    csr_write(frm, 5);
    TRAPS("fadd.d ft0, ft0, ft0, dyn"); TRAPS("vfadd.vv v1, v2, v3"); RUNS("fadd.d ft0, ft0, ft0, rtz"); RUNS("fsgnj.d ft0, ft0, ft1");
    TRAPS(".insn r 0x53, 5, 1, ft0, ft0, ft0");
    csr_write(fcsr, 0);

    // interrupts landing inside FDIV, FSQRT and a vector divide must not change any result
    csr_write(mie, 0x80); REG64(0x2004000) = REG64(0x200BFF8) + 100; csr_set(mstatus, 8);
    for (int i = 0; i < 8; ++i) { double x = 3.0 + i; v[i] = x; }
    double x = 2.0, want = 0, got;
    for (int i = 0; i < 300; ++i) {
        __asm__ volatile("fdiv.d %0, %1, %2\n fsqrt.d %0, %0" : "=f"(got) : "f"(x), "f"(v[i & 7]));
        if (i < 8) w[i] = got;
        want = w[i & 7];
        CHECK(got == want);
        __asm__ volatile("vsetivli x0, 8, e64, m1, tu, mu\n vle64.v v1, (%0)\n vfdiv.vv v2, v1, v1\n vfmul.vv v2, v2, v1\n vse64.v v2, (%1)" :: "r"(v), "r"(page) : "memory");
        for (int k = 0; k < 8; ++k) CHECK(((double *)(void *)page)[k] == v[k]);
    }
    __asm__ volatile("csrci mstatus, 8"); CHECK(ticks > 50);

    for (int o = 0; o < 24; ++o) {
        uint8_t b[48]; double r; float s;
        __asm__ volatile("fsd %2, 0(%3)\n fld %0, 0(%3)\n fsw %4, 9(%3)\n flw %1, 9(%3)" : "=&f"(r), "=&f"(s) : "f"(v[o & 7]), "r"(b + o), "f"(1.5f) : "memory");
        CHECK(r == v[o & 7] && s == 1.5f);
    }
    SMC_TLB_GVA = SMC_TLB_HPA = (uintptr_t)page >> 12; SMC_TLB_CTRL = 0x300;
    __asm__ volatile("fsd %0, 64(%1)" :: "f"(v[3]), "r"(page) : "memory");
    CHECK(cause_seen == 24 && tval_seen == (uintptr_t)page + 64 && *(double *)(void *)(page + 64) == v[3]);
    put_str("[PASS] floating point and traps\n");
    return 0;
}
