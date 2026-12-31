// Self-modifying-code watch: a store to a page marked "translated code" traps before it happens,
// the handler drops the stale translation and the store is then re-executed. Also checks the
// guest -> host page remap and that hart 3 gets its interrupt.
#include "omni.h"
static uint8_t page[2][4096] __attribute__((aligned(4096)));
static volatile uint64_t traps, last_gpa, irqs;
static volatile int translation_valid = 1;
static void watch(int slot, void *gva, void *hpa, int jit, int valid) {
    SMC_TLB_GVA = (uintptr_t)gva >> 12; SMC_TLB_HPA = (uintptr_t)hpa >> 12;
    SMC_TLB_CTRL = (uint64_t)slot | (uint64_t)jit << 8 | (uint64_t)valid << 9;
}
uint64_t trap(uint64_t cause, uint64_t epc, uint64_t tval, uint64_t *f) {
    (void)f;
    if (cause == 24) {
        ++traps; last_gpa = tval; translation_valid = 0;
        watch(0, page[0], page[0], 0, 1);                 // unprotect, then retry the store
        return epc;
    }
    if (cause == (1ull << 63 | 11)) { ++irqs; SMC_IRQ_MASK = 0; return epc; }
    put_str("[FAIL] unexpected trap "); put_hex(cause); put_str("\n"); finish(9);
}
int main(int hart) {
    if (hart == 3) { csr_write(mie, 0x800); csr_set(mstatus, 8); while (!irqs) __asm__ volatile("wfi"); return 0; }
    if (hart) return 0;
    volatile uint32_t *code = (volatile uint32_t *)(page[0] + 0x120);
    *code = 0x11111111; __asm__ volatile("fence rw, rw");
    SMC_IRQ_MASK = 8;
    watch(0, page[0], page[0], 1, 1);
    CHECK(*code == 0x11111111 && traps == 0);             // reading watched code is free
    *code = 0x22222222;                                   // the guest patches its own code
    CHECK(traps == 1 && translation_valid == 0 && last_gpa == (uintptr_t)code && *code == 0x22222222);
    CHECK((SMC_STATUS & 1) && (SMC_STATUS >> 8 & 3) == 0 && SMC_GPA == (uintptr_t)code && SMC_COUNT == 1);
    while (!irqs) ;
    SMC_STATUS = 1; CHECK(!(SMC_STATUS & 1));
    watch(0, page[0], page[0], 1, 1);                     // a misaligned store that only ends in the page
    *(volatile uint64_t *)((uintptr_t)page - 4) = 0;
    CHECK(traps == 2);
    watch(1, page[1], page[0], 0, 1);                     // remap: page 1 now lands on page 0
    __asm__ volatile("fence rw, rw");
    *(volatile uint64_t *)(page[1] + 0x200) = 0xABCD; __asm__ volatile("fence rw, rw");
    CHECK(*(volatile uint64_t *)(page[0] + 0x200) == 0xABCD);
    watch(1, page[1], page[0], 0, 0); __asm__ volatile("fence rw, rw");
    CHECK(*(volatile uint64_t *)(page[1] + 0x200) == 0);
    put_str("[PASS] SMC trap\n");
    return 0;
}
