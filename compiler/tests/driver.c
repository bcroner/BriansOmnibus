/* Calls every guest function with the same inputs and prints one hash per function.
 *   NATIVE:      the functions are linked in directly (the reference)
 *   otherwise:   they are translated code, entered through the enter() stub; <lift.h> is the
 *                table omnibus_lift wrote and the image sits at LIFT_IMAGE
 *   BARE:        printed through omni.h (omnibus_sim or QEMU system mode), else through write(2) */
#include <stdint.h>
#include "guest_list.h"
#ifndef ROUNDS
#define ROUNDS 200
#endif
#ifdef BARE
#include "omni.h"
static void out(const char *s) { put_str(s); }
#elif defined(NATIVE)
#include <stdio.h>
static void out(const char *s) { fputs(s, stdout); }
#else
static long sys(long n, long a, long b, long c) { register long a0 __asm__("a0") = a, a1 __asm__("a1") = b, a2 __asm__("a2") = c, a7 __asm__("a7") = n; __asm__ volatile("ecall" : "+r"(a0) : "r"(a1), "r"(a2), "r"(a7) : "memory"); return a0; }
static void out(const char *s) { long n = 0; while (s[n]) ++n; sys(64, 1, (long)s, n); }
void *memset(void *d, int c, unsigned long n) { char *p = d; while (n--) *p++ = (char)c; return d; }
#endif
#ifndef BARE
static uint64_t rnd(uint64_t *s) { uint64_t x = *s; x ^= x >> 12; x ^= x << 25; x ^= x >> 27; *s = x; return x * 0x2545F4914F6CDD1Dull; }
#endif

#ifdef NATIVE
#define X(n) uint64_t n(uint64_t, uint64_t, uint64_t, uint8_t *);
GUEST_INT(X) GUEST_VEC(X) GUEST_FP(X)
#undef X
#define CALL(n, a, b, c, p) n(a, b, c, p)
#else
#include <lift.h>
struct ctx { uint64_t gpr[32]; uint8_t v[32][32]; };
#ifdef BARE
static uint64_t guest_cycles, guest_instret;
#endif
static struct ctx ctx __attribute__((aligned(64)));
static uint8_t guest_stack[16384] __attribute__((aligned(64)));
#define X(n, a) static const uint64_t at_##n = a;
#pragma GCC diagnostic ignored "-Wunused-variable"
LIFT_FUNCTIONS(X)
#undef X
static uint64_t call(uint64_t fn, uint64_t a, uint64_t b, uint64_t c, uint8_t *p) {
    uint64_t top = (uint64_t)(guest_stack + sizeof guest_stack - 256), i;
    for (i = 0; i < 32; ++i) ctx.gpr[i] = 0x5A5A5A5A5A5A5A5Aull;
#ifdef LIFT_ISA_X86                                   /* Windows x64 calling convention */
    ctx.gpr[1] = a; ctx.gpr[2] = b; ctx.gpr[8] = c; ctx.gpr[9] = (uint64_t)p; ctx.gpr[4] = top - 8;
    ctx.gpr[3] = ctx.gpr[5] = ctx.gpr[12] = 0x1122334455667788ull;
#else
    ctx.gpr[0] = a; ctx.gpr[1] = b; ctx.gpr[2] = c; ctx.gpr[3] = (uint64_t)p; ctx.gpr[31] = top;
    ctx.gpr[19] = ctx.gpr[25] = ctx.gpr[28] = 0x1122334455667788ull;
#endif
#ifdef BARE
    uint64_t t0 = csr_read(mcycle), n0 = csr_read(minstret);
#endif
    ((void (*)(struct ctx *, uint64_t))LIFT_ENTER)(&ctx, fn);
#ifdef BARE
    guest_cycles += csr_read(mcycle) - t0; guest_instret += csr_read(minstret) - n0;
#endif
#ifdef LIFT_ISA_X86                                   /* stack popped, callee-saved registers intact */
    if (ctx.gpr[4] != top || ctx.gpr[3] != ctx.gpr[12] || ctx.gpr[5] != 0x1122334455667788ull) out("[ABI] ");
#else
    if (ctx.gpr[31] != top || ctx.gpr[19] != ctx.gpr[25] || ctx.gpr[28] != 0x1122334455667788ull) out("[ABI] ");
#endif
    return ctx.gpr[0];
}
#define CALL(n, a, b, c, p) call(at_##n, a, b, c, p)
#endif

static void hex(uint64_t v) { char b[18]; for (int i = 15; i >= 0; --i, v >>= 4) b[i] = "0123456789abcdef"[v & 15]; b[16] = '\n'; b[17] = 0; out(b); }
static uint8_t buf[256] __attribute__((aligned(64)));
static uint64_t arg(uint64_t *s) { static const uint64_t e[8] = {0, 1, ~0ull, 0x8000000000000000ull, 0x7FFFFFFFFFFFFFFFull, 0x80000000ull, 0xFFFFFFFFull, 0x7F}; uint64_t r = rnd(s); return (r & 7) == 0 ? e[r >> 8 & 7] : (r & 7) == 1 ? rnd(s) & 0xFFFF : rnd(s); }
#define X(n) { uint64_t s = 0x9E3779B97F4A7C15ull, h = 14695981039346656037ull; \
    for (int i = 0; i < ROUNDS; ++i) { \
        uint64_t a = arg(&s), b = arg(&s), c = arg(&s); for (int k = 0; k < 32; ++k) ((uint64_t *)buf)[k] = rnd(&s); \
        if (i & 1) buf[17] = buf[1]; \
        h = (h ^ CALL(n, a, b, c, buf)) * 1099511628211ull; for (int k = 0; k < 32; ++k) h = (h ^ ((uint64_t *)buf)[k]) * 1099511628211ull; } \
    out(#n " "); hex(h); }
#ifdef BARE
int main(int hart) { if (hart) return 0;
#elif defined(NATIVE)
int main(void) {
#else
__attribute__((noreturn)) void _start(void) {
#endif
    GUEST_INT(X)
#ifndef INT_ONLY
#ifndef NO_VEC
    GUEST_VEC(X)
#endif
#ifndef NO_FP
    GUEST_FP(X)
#endif
#endif
    out("end\n");
#ifdef BARE
    out("# cycles in translated code "); hex(guest_cycles); out("# instructions "); hex(guest_instret);
#endif
#if defined(BARE) || defined(NATIVE)
    return 0;
}
#else
    sys(93, 0, 0, 0); __builtin_unreachable();
}
#endif
