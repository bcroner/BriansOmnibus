// Four harts: AMO counter, LR/SC lock, barrier, misaligned access and coherent instruction fetch.
#include "omni.h"
static volatile uint64_t counter, lock, protected_sum, arrived, done;
static uint32_t code[16] __attribute__((aligned(64)));
static void acquire(void) {
    uint64_t t;
    __asm__ volatile("1: lr.d.aq %0, (%1)\n bnez %0, 1b\n li %0, 1\n sc.d.aq %0, %0, (%1)\n bnez %0, 1b\n" : "=&r"(t) : "r"(&lock) : "memory");
}
static void release(void) { __asm__ volatile("amoswap.d.rl x0, x0, (%0)" :: "r"(&lock) : "memory"); }
int main(int hart) {
    for (int i = 0; i < 500; ++i) {
        __atomic_fetch_add(&counter, (uint64_t)hart + 1, __ATOMIC_RELAXED);
        acquire(); protected_sum += 1; release();
    }
    uint8_t buf[64]; uint64_t s = 99 + (uint64_t)hart;
    for (int i = 0; i < 400; ++i) {
        uint64_t v = rnd(&s); int o = (int)(rnd(&s) % 56);
        *(volatile uint64_t *)(buf + o) = v;
        CHECK(*(volatile uint64_t *)(buf + o) == v);
        CHECK(*(volatile uint32_t *)(buf + o + 3) == (uint32_t)(v >> 24));
        CHECK(*(volatile int16_t *)(buf + o + 5) == (int16_t)(v >> 40));
    }
    __atomic_fetch_add(&done, 1, __ATOMIC_SEQ_CST);
    while (done != HARTS) ;
    // hart 0 rewrites a function the others keep calling; their I-caches must follow without FENCE.I
    int (*fn)(void) = (int (*)(void))(uintptr_t)code;
    if (hart == 0) { code[1] = 0x00008067; __asm__ volatile("fence rw, rw"); code[0] = 0x00100513; __asm__ volatile("fence rw, rw; fence.i"); arrived = 1; }
    while (!arrived) ;
    __asm__ volatile("fence.i");
    CHECK(fn() >= 1);
    __atomic_fetch_add(&done, 1, __ATOMIC_SEQ_CST);
    while (done != 2 * HARTS) ;
    if (hart == 0) { code[0] = 0x00200513; __asm__ volatile("fence rw, rw"); arrived = 2; }
    else { int n = 0; while (fn() != 2) CHECK(++n < 100000); }
    __atomic_fetch_add(&done, 1, __ATOMIC_SEQ_CST);
    while (done != 3 * HARTS) ;
    if (hart == 0) {
        CHECK(counter == 500 * (1 + 2 + 3 + 4)); CHECK(protected_sum == 500 * HARTS);
        put_str("[PASS] SMP\n");
    }
    return 0;
}
