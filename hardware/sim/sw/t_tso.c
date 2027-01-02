// Message passing between two harts, with CSR 0x7C0 = 0 and = 1.
//   writer:  x = i;  y = i;  x = i + 1;       reader: r1 = y..., looks for x's second store before y's
// With RVWMO the store buffer may merge the second store to x into the first, so x = i + 1 can be
// seen while y still holds the old value. Under TSO that must never happen.
#include "omni.h"
static struct { volatile uint64_t v; uint64_t pad[7]; } fill[16] __attribute__((aligned(64)));
static volatile uint64_t x __attribute__((aligned(64))), y __attribute__((aligned(64)));
static volatile uint64_t phase, ready, stop, bad;
static void writer(int tso, int n) {
    csr_write(0x7C0, tso);
    for (int i = 1; i <= n; ++i) {
        uint64_t a = 2 * (uint64_t)i;
        for (volatile int k = i % 7; k > 0; --k) ;        // slide against the reader: the two loops can lock in step
        __asm__ volatile("sd %0, 0(%3)\n sd %1, 0(%4)\n sd %1, 0(%5)\n sd %2, 0(%4)\n"
            :: "r"(a), "r"(a), "r"(a + 1), "r"(&fill[i & 15].v), "r"(&x), "r"(&y) : "memory");
        __asm__ volatile("fence rw, rw");
    }
    csr_write(0x7C0, 0);
}
int main(int hart) {
    if (hart > 1) return 0;
    if (hart == 1) {
        for (uint64_t p = 1; p <= 2; ++p) {
            while (phase != p) ;
            uint64_t b = 0;
            ready = p;
            while (stop != p) {
                uint64_t rx, ry;
                __asm__ volatile("ld %0, 0(%2)\n ld %1, 0(%3)\n" : "=&r"(rx), "=&r"(ry) : "r"(&x), "r"(&y) : "memory");
                if ((rx & 1) && ry < (rx & ~1ull)) ++b;   // new x, old y: stores became visible out of order
            }
            bad = b; __asm__ volatile("fence rw, rw"); ready = 0;
        }
        return 0;
    }
    uint64_t seen[2];
    for (int tso = 0; tso < 2; ++tso) {
        x = y = 0; __asm__ volatile("fence rw, rw");
        phase = (uint64_t)tso + 1;
        while (ready != (uint64_t)tso + 1) ;
        writer(tso, 4000);
        stop = (uint64_t)tso + 1;
        while (ready != 0) ;
        __asm__ volatile("fence rw, rw");
        seen[tso] = bad;
    }
    put_str("reordered stores seen: RVWMO 0x"); put_hex(seen[0]); put_str(", TSO 0x"); put_hex(seen[1]); put_str("\n");
    CHECK(seen[1] == 0);
    CHECK(seen[0] > 0);                                   // otherwise the CSR does nothing
    put_str("[PASS] TSO mode\n");
    return 0;
}
