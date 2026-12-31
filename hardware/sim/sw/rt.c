#include "omni.h"
void finish(int code) {
    __asm__ volatile("fence rw, rw");
    REG32(0x100000) = code ? (uint32_t)code << 16 | 0x3333 : 0x5555;
    for (;;) __asm__ volatile("wfi");
}
void put_str(const char *s) { while (*s) *(volatile uint8_t *)0x10000000 = (uint8_t)*s++; }
void put_hex(uint64_t v) {
    char b[17]; for (int i = 15; i >= 0; --i, v >>= 4) b[i] = "0123456789abcdef"[v & 15];
    b[16] = 0; put_str(b);
}
__attribute__((weak)) uint64_t trap(uint64_t cause, uint64_t epc, uint64_t tval, uint64_t *x) {
    (void)x; put_str("[FAIL] trap cause="); put_hex(cause); put_str(" epc="); put_hex(epc);
    put_str(" tval="); put_hex(tval); put_str("\n"); finish(99);
}
void *memcpy(void *d, const void *s, size_t n) { char *a = d; const char *b = s; while (n--) *a++ = *b++; return d; }
void *memset(void *d, int c, size_t n) { char *a = d; while (n--) *a++ = (char)c; return d; }
