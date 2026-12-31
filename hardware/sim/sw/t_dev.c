// Timer and software interrupts, WFI, the hypervisor windows, and the BriansBonerCores DMA engine.
#include "omni.h"
#define BN(o) REG32(0x30002000 + (o))
static volatile uint64_t timer_hits, soft_hits;
uint64_t trap(uint64_t cause, uint64_t epc, uint64_t tval, uint64_t *f) {
    (void)tval; (void)f;
    uint64_t h = csr_read(mhartid);
    if (cause == (1ull << 63 | 7)) { ++timer_hits; REG64(0x2004000 + 8 * h) = ~0ull; return epc; }
    if (cause == (1ull << 63 | 3)) { REG32(0x2000000 + 4 * h) = 0; __atomic_fetch_add(&soft_hits, 1, __ATOMIC_SEQ_CST); return epc; }
    put_str("[FAIL] trap "); put_hex(cause); put_str("\n"); finish(9);
}
int main(int hart) {
    csr_write(mie, 0x88); csr_set(mstatus, 8);
    if (hart) { uint64_t n = soft_hits; (void)n; while (soft_hits < 3) __asm__ volatile("nop"); return 0; }
    REG64(0x2004000) = REG64(0x200BFF8) + 500;
    while (!timer_hits) __asm__ volatile("wfi");
    for (int h = 1; h < 4; ++h) REG32(0x2000000 + 4 * h) = 1;
    while (soft_hits < 3) ;
    REG64(0x30000040) = 0x1122334455667788ull; REG64(0x30001040) = 5;
    CHECK(REG64(0x30000040) == 0x1122334455667788ull && REG64(0x30001040) == 5);

    BN(0x00) = 1;                                          // accelerator out of reset
    BN(0x60) = 0;
    for (uint32_t i = 0; i < 16; ++i) BN(0x64) = 0xA0000000u + i;   // 16 edges into the clause SRAM
    BN(0x50) = 0; BN(0x54) = 16u | 1u << 16 | 1u << 24;    // base, 16 edges, to v1.. of core 0
    BN(0x58) = 1;
    int n = 0; while (!(BN(0x5C) & 2)) CHECK(++n < 1000);
    CHECK(BN(0x5C) >> 16 == 16 && (BN(0x5C) >> 2 & 31) == 2);
    CHECK(BN(0x70) == 0xA0000008u && BN(0x74) == 0xA0000009u);
    BN(0x30) = 0x40; BN(0x34) = 7; BN(0x3C) = 1;           // L1 write raises a snoop
    n = 0; while (!(BN(0x04) & 16)) CHECK(++n < 100);
    CHECK(BN(0x08) == 0x40);
    put_str("[PASS] devices and accelerator\n");
    return 0;
}
