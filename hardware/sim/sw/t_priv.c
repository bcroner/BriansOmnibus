// Supervisor mode and Sv39 where the official tests do not look: instructions and data that cross
// pages, faults on the second half, stale and accessed/dirty bits, MPRV, the code-page watch
// underneath an address space, and interrupts through the PLIC.
#include "omni.h"
#define PLIC(o) (*(volatile uint32_t *)(uintptr_t)(0x0C000000 + (o)))
#define UART8(o) (*(volatile uint8_t *)(uintptr_t)(0x10000000 + (o)))
enum { V = 1, R = 2, W = 4, X = 8, U = 16, A = 64, D = 128, RWX = V | R | W | X | A | D };
static uint64_t root[512] __attribute__((aligned(4096))), mid[512] __attribute__((aligned(4096))), leaf[512] __attribute__((aligned(4096)));
static uint8_t frame[4][4096] __attribute__((aligned(4096)));
#define VA 0x40000000ull
static volatile uint64_t cause, epc, tval, fix, count, claimed, after_user;

// Runs in U mode at another address, so it must be position independent. li needs no memory.
__asm__(".balign 4096\nucode:\nuser_flags:\n .insn r 0x0B, 0, 0, x10, x10, x10\n .insn r 0x0B, 4, 0, x10, x10, x10\n csrwi 0x800, 1\n ecall\n csrr t0, 0x5C0\n ecall\n .balign 4096\n");
extern uint8_t ucode[], user_flags[];
uint64_t trap(uint64_t c, uint64_t pc, uint64_t tv, uint64_t *f) {
    (void)f;
    if (c == 9) { csr_set(mstatus, 0x1800); return pc + 4; }          // ecall from S: carry on in M mode
    if (c == 8) { csr_set(mstatus, 0x1800); return after_user; }
    cause = c; epc = pc; tval = tv; ++count;
    if (c == (1ull << 63 | 11)) { claimed = PLIC(0x200004); UART8(1) = 0; PLIC(0x200004) = (uint32_t)claimed; return pc; }
    if (c == 1) { csr_write(0x3A0, 0x1F1F); return pc; }               // allow execution and retry
    if (c == 24) { SMC_TLB_CTRL = 0; return pc; }
    if (fix) {                                                        // repair the page table and retry
        uint64_t old = leaf[(tv - VA) >> 12];
        leaf[(tv - VA) >> 12] = fix; fix = 0;
        if ((old & (V | A)) == (V | A) && !((old ^ leaf[(tv - VA) >> 12]) & D)) __asm__ volatile("sfence.vma");   // only a changed permission needs this
        return pc;
    }
    return pc + 4;
}
static uint64_t pte(const void *p, uint64_t bits) { return (uint64_t)(uintptr_t)p >> 12 << 10 | bits; }
static void to_s(void) { __asm__ volatile("csrc mstatus, %0\n csrs mstatus, %1\n la t0, 1f\n csrw mepc, t0\n mret\n1:" :: "r"(0x1800ul), "r"(0x800ul) : "t0", "memory"); }
static void umode(uint64_t pc) {
    __asm__ volatile("la t0, 1f\n sd t0, (%2)\n csrc mstatus, %1\n csrw mepc, %0\n mret\n.align 2\n1:" :: "r"(pc), "r"(0x1800ul), "r"(&after_user) : "t0", "a0", "memory");
}
static void to_m(void) { __asm__ volatile("ecall" ::: "memory"); }
static void sfence(void) { __asm__ volatile("sfence.vma" ::: "memory"); }
#define LD(p) ({ uint64_t v_; __asm__ volatile(".option push\n.option norvc\n ld %0, 0(%1)\n.option pop" : "=r"(v_) : "r"(p), "0"(0) : "memory"); v_; })
#define SD(p, v) __asm__ volatile(".option push\n.option norvc\n sd %0, 0(%1)\n.option pop" :: "r"((uint64_t)(v)), "r"(p) : "memory")
#define EXPECT(c, t) do { CHECK(count == 1); CHECK(cause == (c)); CHECK(tval == (t)); count = 0; } while (0)

int main(int hart) {
    if (hart) return 0;
    root[2] = 0x80000000ull >> 2 | RWX;                                 // 1 GB identity page for this program
    root[0] = RWX;                                                      // and one for the devices
    root[1] = pte(mid, V); mid[0] = pte(leaf, V);
    leaf[0] = pte(frame[2], RWX); leaf[1] = pte(frame[0], RWX);         // neighbours in VA, not in memory
    // addi a0, a0, 1234 across the page boundary, then c.jr ra
    uint32_t addi = 1234u << 20 | 10 << 15 | 10 << 7 | 0x13;
    *(uint16_t *)(void *)(frame[2] + 0xFFE) = (uint16_t)addi;
    *(uint16_t *)(void *)frame[0] = (uint16_t)(addi >> 16);
    *(uint16_t *)(void *)(frame[0] + 2) = 0x8082;
    __asm__ volatile("fence.i");
    csr_write(0x3B0, ~0ull >> 10); csr_write(0x3A0, 0x1F);               // PMP: everything open for now
    csr_write(satp, 8ull << 60 | (uintptr_t)root >> 12); sfence();
    CHECK(csr_read(satp) >> 60 == 8);
    uint64_t (*fn)(uint64_t) = (uint64_t (*)(uint64_t))(uintptr_t)(VA + 0xFFE);

    to_s(); uint64_t r = fn(1); to_m(); CHECK(r == 1235 && count == 0);
    leaf[1] = 0; sfence(); fix = pte(frame[0], RWX);                    // second half not mapped
    to_s(); r = fn(2); to_m(); CHECK(r == 1236 && epc == VA + 0xFFE); EXPECT(12, VA + 0x1000);
    leaf[0] = pte(frame[2], RWX & ~X); sfence(); fix = pte(frame[2], RWX);   // first half not executable
    to_s(); r = fn(3); to_m(); CHECK(r == 1237 && epc == VA + 0xFFE); EXPECT(12, VA + 0xFFE);

    for (int i = 0; i < 8; ++i) { frame[2][0xFF8 + i] = (uint8_t)(0x10 + i); frame[0][i] = (uint8_t)(0x20 + i); }
    to_s(); r = LD(VA + 0xFFD); to_m(); CHECK(r == 0x2423222120171615ull && count == 0);
    to_s(); SD(VA + 0xFFD, ~0ull); to_m(); EXPECT(6, VA + 0xFFD);        // left to the firmware, and nothing written:
    CHECK(frame[2][0xFFD] == 0x15 && frame[0][0] == 0x20);
    leaf[1] = 0; sfence(); fix = pte(frame[0], RWX);
    to_s(); r = LD(VA + 0xFFD); to_m(); CHECK(r == 0x2423222120171615ull); EXPECT(13, VA + 0x1000);

    leaf[2] = pte(frame[1], RWX & ~(A | D)); sfence(); fix = pte(frame[1], RWX & ~D);
    to_s(); (void)LD(VA + 0x2000); to_m(); EXPECT(13, VA + 0x2000);
    fix = pte(frame[1], RWX);                                           // now cached clean: a store must look again
    to_s(); SD(VA + 0x2008, 77); to_m(); EXPECT(15, VA + 0x2008); CHECK(*(uint64_t *)(void *)(frame[1] + 8) == 77);
    leaf[2] = pte(frame[1], RWX & ~D); sfence(); to_s(); (void)LD(VA + 0x2000); to_m();
    leaf[2] = pte(frame[1], RWX); to_s(); SD(VA + 0x2010, 78); to_m(); CHECK(count == 0 && *(uint64_t *)(void *)(frame[1] + 16) == 78);

    leaf[3] = pte(frame[3], RWX | U); sfence();                         // a user page: S needs SUM, and may never execute it
    to_s(); (void)LD(VA + 0x3000); to_m(); EXPECT(13, VA + 0x3000);
    csr_set(sstatus, 1ul << 18); to_s(); SD(VA + 0x3000, 5); to_m(); CHECK(count == 0 && LD((uintptr_t)frame[3]) == 5);
    leaf[3] = pte(frame[3], V | X | A | D); sfence();
    to_s(); (void)LD(VA + 0x3000); to_m(); EXPECT(13, VA + 0x3000);
    csr_set(sstatus, 1ul << 19); to_s(); r = LD(VA + 0x3000); to_m(); CHECK(count == 0 && r == 5);     // MXR
    to_s(); (void)LD(0x8000004000000000ull); to_m(); EXPECT(13, 0x8000004000000000ull);                // not canonical
    mid[1] = pte((void *)0x80001000, RWX); sfence(); to_s(); (void)LD(VA + 0x200000); to_m(); EXPECT(13, VA + 0x200000);   // misaligned 2 MB page
    mid[1] = pte((void *)0x10000000, V); sfence(); to_s(); (void)LD(VA + 0x200000); to_m(); EXPECT(5, VA + 0x200000);      // table outside RAM

    csr_write(mscratch, 0x20800);                                       // MPRV with MPP = S: M mode loads through the page table
    __asm__ volatile(".option push\n.option norvc\n csrc mstatus, %2\n csrr t0, mscratch\n csrs mstatus, t0\n ld %0, 0(%1)\n csrc mstatus, t0\n.option pop"
        : "=&r"(r) : "r"(VA + 0x2008), "r"(0x1800ul) : "t0", "memory");
    CHECK(r == 77 && count == 0);

    SMC_TLB_GVA = SMC_TLB_HPA = (uintptr_t)frame[1] >> 12; SMC_TLB_CTRL = 0x300;       // watch a physical page
    to_s(); SD(VA + 0x2020, 99); to_m(); EXPECT(24, VA + 0x2020);
    CHECK(REG64(0x20000008) == (uintptr_t)frame[1] + 0x20 && *(uint64_t *)(void *)(frame[1] + 0x20) == 99);

    to_s(); __asm__ volatile(".option push\n.option norvc\n csrr t0, mstatus\n.option pop" ::: "t0"); to_m(); CHECK(count == 1 && cause == 2); count = 0;

    PLIC(40) = 1; PLIC(0x2000) = 1u << 10; csr_write(mie, 0x800); csr_set(mstatus, 8);  // UART: source 10, to hart 0 M mode
    UART8(1) = 2; for (volatile int i = 0; i < 100; ++i) {}
    CHECK(count == 1 && cause == (1ull << 63 | 11) && claimed == 10); count = 0;
    csr_write(mie, 0); PLIC(0x2000) = 0; PLIC(0x2080) = 1u << 10; UART8(1) = 2;          // and to its S mode
    for (volatile int i = 0; i < 100; ++i) {}
    CHECK(csr_read(mip) & 0x200);
    csr_clear(mip, 0x200); CHECK(csr_read(mip) & 0x200);                // the wire, not a latched bit
    csr_set(mip, 2); csr_clear(mip, 2);                                 // changing another bit must not latch the wire
    UART8(1) = 0; CHECK(PLIC(0x201004) == 10); PLIC(0x201004) = 10; CHECK(!(csr_read(mip) & 0x200));
    // ---- user mode and X-Omnibus: off until CSR 0x5C0 says so, and "dirty" only when used
    leaf[4] = pte(ucode, V | R | X | U | A | D); sfence();
    uint64_t u = VA + 0x4000 + ((uintptr_t)user_flags & 0xFFF);
    CHECK((uintptr_t)user_flags >> 12 == (uintptr_t)ucode >> 12 && csr_read(0x5C0) == 0);
    umode(u); CHECK(count == 3 && cause == 2 && epc == u + 8); count = 0;       // two flag operations and a CSR write
    csr_write(0x5C0, 1); umode(u + 12); CHECK(count == 0 && csr_read(0x5C0) == 1);           // only an ecall
    umode(u); CHECK(count == 0 && csr_read(0x5C0) == 3 && csr_read(0x801) == 0x12 && csr_read(0x7C0) == 1); // Z, P; ordering on
    csr_write(0x5C0, 1); umode(u + 16); CHECK(count == 1 && cause == 2); count = 0;          // user mode may not touch 0x5C0
    csr_write(0x800, 0);

    // ---- physical memory protection. Entry 0: one page, nothing allowed; entry 1: the rest
    csr_write(0x3A0, 0); csr_write(0x3B1, ~0ull >> 10); csr_write(0x3B0, (uintptr_t)frame[1] >> 2 | 0x1FF); csr_write(0x3A0, 0x1F18);
    CHECK(csr_read(0x3A0) == 0x1F18 && csr_read(0x3B0) == ((uintptr_t)frame[1] >> 2 | 0x1FF));
    LD((uintptr_t)frame[1]); CHECK(count == 0);                         // M mode is not bound by it
    to_s(); (void)LD(VA + 0x2000); to_m(); EXPECT(5, VA + 0x2000);
    to_s(); SD((uintptr_t)frame[1] + 8, 1); to_m(); EXPECT(7, (uintptr_t)frame[1] + 8); CHECK(*(uint64_t *)(void *)(frame[1] + 8) == 77);
    to_s(); __asm__ volatile("amoadd.d t2, %1, (%0)" :: "r"((uintptr_t)frame[1] + 8), "r"(5ul) : "t2", "memory"); to_m(); EXPECT(7, (uintptr_t)frame[1] + 8);
    to_s(); (void)LD((uintptr_t)frame[1] - 8); (void)LD((uintptr_t)frame[1] + 4096); to_m(); CHECK(count == 0);     // the neighbours are fine
    csr_write(0x3A0, 0x1F1B); to_s(); (void)LD(VA + 0x2000); to_m(); CHECK(count == 0);                             // read and write
    csr_write(0x3A0, 0x1F19); to_s(); (void)LD(VA + 0x2000); SD(VA + 0x2008, 1); to_m(); EXPECT(7, VA + 0x2008);    // read only
    csr_write(0x3B0, (uintptr_t)frame[0] >> 2 | 0x1FF); csr_write(0x3A0, 0x1F1B);                                    // no execute, on the second half of an instruction
    *(uint32_t *)(void *)frame[0] = 0x80820000u | addi >> 16; *(uint16_t *)(void *)(frame[2] + 0xFFE) = (uint16_t)addi; __asm__ volatile("fence.i");
    to_s(); r = fn(4); to_m(); CHECK(r == 1238 && epc == VA + 0xFFE); EXPECT(1, VA + 0x1000);
    csr_write(0x3B0, (uintptr_t)mid >> 2 | 0x1FF); csr_write(0x3A0, 0x1F18); sfence();                               // a page table the walker may not read
    to_s(); (void)LD(VA + 0x3000); to_m(); EXPECT(5, VA + 0x3000);
    csr_write(0x3B0, (uintptr_t)frame[2] >> 2); csr_write(0x3B1, ((uintptr_t)frame[2] + 4096) >> 2); csr_write(0x3B2, ~0ull >> 10);
    csr_write(0x3A0, 0x1F8800); sfence();                               // entry 1: TOR, locked, no access: binds M mode as well
    LD((uintptr_t)frame[2] + 8); EXPECT(5, (uintptr_t)frame[2] + 8);
    csr_write(0x3A0, 0x1F0F0F); csr_write(0x3B1, 0); csr_write(0x3B0, 0);                                            // locked: entry 1 and both its addresses stay
    CHECK((csr_read(0x3A0) >> 8 & 0xFF) == 0x88); LD((uintptr_t)frame[2] + 8); EXPECT(5, (uintptr_t)frame[2] + 8);
    put_str("[PASS] privilege modes, Sv39, PMP, PLIC and user-mode X-Omnibus\n");
    return 0;
}
