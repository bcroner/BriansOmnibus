/* Test guests. Compiled for Windows x86-64 and macOS ARM64, translated to RV64, and compared with
 * the same source compiled natively. Written so that every result is defined by the C standard
 * (or by GNU C's -fwrapv), hence identical everywhere. */
#include <stdint.h>
#include <stddef.h>
#if defined(_WIN32)
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __attribute__((visibility("default")))
#endif
#define F(name) EXPORT uint64_t name(uint64_t a, uint64_t b, uint64_t c, uint8_t *buf)
#define U (void)a; (void)b; (void)c; (void)buf
#define NOINLINE __attribute__((noinline))
typedef unsigned __int128 u128;
typedef __int128 s128;
static inline uint64_t mix(uint64_t h, uint64_t v) { return (h ^ v) * 0x100000001B3ull + (h >> 29); }

void *memset(void *d, int ch, size_t n) { volatile uint8_t *p = d; while (n--) *p++ = (uint8_t)ch; return d; }
void *memcpy(void *d, const void *s, size_t n) { volatile uint8_t *p = d; const uint8_t *q = s; while (n--) *p++ = *q++; return d; }

F(arith64) { U; uint64_t r = a + b * 3 - c; r ^= (a & b) | (~c & a); r += (int64_t)(a - b) < 0 ? 7 : 9; return r - (b >> 1) + -a; }
F(arith32) { U; uint32_t x = (uint32_t)a, y = (uint32_t)b, z = (uint32_t)c; x += y * 5; y -= z; x ^= y; x = -x + ~z; return x + (uint64_t)(int32_t)y; }
F(arith16) { U; uint16_t x = (uint16_t)a, y = (uint16_t)b; x = (uint16_t)(x + y); y = (uint16_t)(y - (uint16_t)c); *(uint16_t *)buf = (uint16_t)(*(uint16_t *)buf + x); return (uint64_t)x << 32 | (uint16_t)(x ^ y) | (uint64_t)(int16_t)y << 48; }
F(arith8) { U; uint8_t x = (uint8_t)a, y = (uint8_t)(b >> 8); x = (uint8_t)(x - y); buf[1] = (uint8_t)(buf[1] + x); buf[2] ^= y; return x + 256u * (uint8_t)(y + (uint8_t)c) + (uint64_t)((int8_t)x < (int8_t)y) * 65536; }
F(compare_all) {
    U; uint64_t r = 0; int64_t sa = (int64_t)a, sb = (int64_t)b; int32_t ia = (int32_t)a, ib = (int32_t)c; uint32_t ua = (uint32_t)a, uc = (uint32_t)c;
    int8_t ba = (int8_t)a, bb = (int8_t)b; uint16_t ha = (uint16_t)a, hb = (uint16_t)b;
#define P(e) r = r * 2 + (uint64_t)(e)
    P(a < b); P(a <= b); P(a > b); P(a >= b); P(a == b); P(a != b); P(sa < sb); P(sa <= sb); P(sa > sb); P(sa >= sb);
    P(ia < ib); P(ia <= ib); P(ia > ib); P(ia >= ib); P(ua < uc); P(ua <= uc); P(ua > uc); P(ua >= uc); P(ua == uc);
    P(ba < bb); P(ba >= bb); P((uint8_t)ba < (uint8_t)bb); P(ha < hb); P(ha > hb); P((int16_t)ha <= (int16_t)hb); P(sa < 0); P(ia >= 0); P(ba < 0); P(a > 1000); P(sa < -5); P(ia == 12);
    return r;
}
F(shifts) {
    U; unsigned n = b & 63, m = c & 31; uint64_t r = a << n; r = mix(r, a >> n); r = mix(r, (uint64_t)((int64_t)a >> n));
    r = mix(r, (uint32_t)a << m); r = mix(r, (uint32_t)a >> m); r = mix(r, (uint64_t)(int64_t)((int32_t)a >> m)); r = mix(r, (uint16_t)((uint16_t)a >> (m & 15))); r = mix(r, (uint8_t)((uint8_t)a << (m & 7)));
    r = mix(r, a << 13); r = mix(r, a >> 7); r = mix(r, (uint64_t)((int64_t)a >> 41)); r = mix(r, (uint32_t)a >> 3); if ((a >> n) == 0) r ^= 1; return r;
}
F(rotates) { U; unsigned n = b & 63, m = c & 31; uint64_t r = (a << n) | (a >> (-n & 63)); uint32_t x = (uint32_t)a; r = mix(r, (x << m) | (x >> (-m & 31))); r = mix(r, (x >> 7) | (x << 25)); r = mix(r, (a >> 17) | (a << 47)); return mix(r, (a >> n) | (b << (-n & 63))); }
F(bitfields) { U; struct { uint64_t p : 5, q : 11, r : 20, s : 28; } f; f.p = a & 31; f.q = b & 2047; f.r = c & 0xFFFFF; f.s = a >> 36; f.q = (f.q + 3u) & 2047; struct { int64_t x : 9, y : 23, z : 32; } g; g.x = (int64_t)(a & 511) - 256; g.y = (int32_t)(b << 9) >> 9; g.z = (int32_t)c; return mix(mix(f.p + f.q * 3u, f.r), f.s) + (uint64_t)(g.x + g.y - g.z); }
F(mul_wide) { U; u128 p = (u128)a * b; s128 q = (s128)(int64_t)a * (int64_t)c; uint64_t r = (uint64_t)(p >> 64) ^ (uint64_t)p; r = mix(r, (uint64_t)((u128)q >> 64)); r = mix(r, (uint64_t)(uint32_t)a * (uint32_t)b); r = mix(r, (uint64_t)((int64_t)(int32_t)a * (int32_t)c)); return mix(r, a * 1000003u); }
F(divide64) { U; uint64_t d = b | 1; int64_t e = (int64_t)(c >> 20) + 3; uint64_t r = a / d; r = mix(r, a % d); r = mix(r, (uint64_t)((int64_t)a / e)); r = mix(r, (uint64_t)((int64_t)a % e)); r = mix(r, a / 10); r = mix(r, a % 1000); r = mix(r, (uint64_t)((int64_t)b / 7)); return mix(r, (a >> 3) / ((b & 0xFFFF) + 1)); }
F(divide32) { U; uint32_t x = (uint32_t)a, y = (uint32_t)b | 1; int32_t s = (int32_t)a, t = (int32_t)((c & 0xFFFF) + 2); uint64_t r = x / y; r = mix(r, x % y); r = mix(r, (uint64_t)(int64_t)(s / t)); r = mix(r, (uint64_t)(int64_t)(s % t)); r = mix(r, x / 10); return mix(r, (uint64_t)(int64_t)(s / -13)); }
F(divide_small) { U; volatile uint8_t p = (uint8_t)a, q = (uint8_t)(b | 1); volatile uint16_t h = (uint16_t)a, k = (uint16_t)(b | 1); volatile int16_t i = (int16_t)a, j = 77; return (uint64_t)(p / q) + 256u * (uint64_t)(p % q) + ((uint64_t)(h / k) << 16) + ((uint64_t)(h % k) << 32) + ((uint64_t)(uint16_t)(i / j) << 48) + (uint64_t)(i % j); }
F(overflow) {
    U; uint64_t r = 0, o; int64_t s; int32_t i; uint32_t u;
    r = r * 2 + __builtin_add_overflow(a, b, &o); r += o; r = r * 2 + __builtin_sub_overflow(a, b, &o); r += o; r = r * 2 + __builtin_add_overflow((int64_t)a, (int64_t)b, &s); r += (uint64_t)s;
    r = r * 2 + __builtin_sub_overflow((int64_t)a, (int64_t)c, &s); r += (uint64_t)s; r = r * 2 + __builtin_mul_overflow((int64_t)a, (int64_t)(b & 0xFFF), &s); r += (uint64_t)s; r = r * 2 + __builtin_mul_overflow(a, b & 0xFFFF, &o); r += o;
    r = r * 2 + __builtin_add_overflow((int32_t)a, (int32_t)b, &i); r += (uint64_t)(int64_t)i; r = r * 2 + __builtin_mul_overflow((int32_t)a, (int32_t)c, &i); r += (uint64_t)(int64_t)i; r = r * 2 + __builtin_sub_overflow((uint32_t)a, (uint32_t)b, &u); return r + u;
}
F(wide_add) { u128 x = (u128)a << 64 | b, y = (u128)c << 64 | *(uint64_t *)buf, z = x + y, w = x - y; z += w >> 3; if (x < y) z ^= 5; return (uint64_t)z ^ (uint64_t)(z >> 64) ^ (uint64_t)(w << 9 >> 64); }
F(bits_count) { U; uint64_t x = a | 1; uint32_t y = (uint32_t)b | 1; uint64_t r = (uint64_t)__builtin_ctzll(x << (c & 31)); r = r * 100 + (uint64_t)__builtin_clzll(x); r = r * 100 + (uint64_t)__builtin_ctz(y); r = r * 100 + (uint64_t)__builtin_clz(y); r = r * 100 + (uint64_t)__builtin_popcountll(a); return r * 2 + (uint64_t)__builtin_parityll(b); }
F(byteswap) { U; uint64_t r = __builtin_bswap64(a); r = mix(r, __builtin_bswap32((uint32_t)b)); return mix(r, __builtin_bswap16((uint16_t)c)); }
F(branches) { U; uint64_t r = 0; for (int i = 0; i < 40; ++i) { if (a & 1) r += b; else if (b & 2) r ^= a; else if ((int64_t)c < 0) r -= 3; else r = r << 1 | r >> 63; if (r > a) { if (r & 8) continue; r += 17; } a = a >> 1 | a << 63; b = b * 5 + 1; c += 0x0123456789ABCDEFull; } return r; }
F(switch_case) { U; uint64_t r = 1; for (int i = 0; i < 16; ++i, a >>= 4) switch (a & 15) { case 0: r += b; break; case 1: r *= 3; break; case 2: r ^= c; break; case 3: r -= 9; case 4: r = ~r; break; case 7: r <<= 1; break; case 9: r += 100; break; case 12: return r; default: r = r * 7 + (a & 15); } return r; }
F(gcd) { U; a >>= 24; b = (b >> 30) | 1; while (b) { uint64_t t = a % b; a = b; b = t; } return a; }
static NOINLINE uint64_t fib(unsigned n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
F(fib_rec) { U; return fib((unsigned)(a % 11)) * 1000 + fib((unsigned)(b % 9)); }
F(crc32_bitwise) { U; uint32_t h = ~0u; for (int i = 0; i < 48; ++i) { h ^= buf[i]; for (int k = 0; k < 8; ++k) h = h & 1 ? h >> 1 ^ 0xEDB88320u : h >> 1; } return ~h + a; }
F(sort_words) { U; int32_t *v = (int32_t *)buf; for (int i = 1; i < 32; ++i) { int32_t x = v[i]; int j = i - 1; while (j >= 0 && v[j] > x) { v[j + 1] = v[j]; --j; } v[j + 1] = x; } return (uint64_t)(int64_t)v[0] ^ (uint64_t)(uint32_t)v[31]; }
F(sieve) { U; for (int i = 0; i < 200; ++i) buf[i] = 1; int n = 0; for (int i = 2; i < 200; ++i) if (buf[i]) { ++n; for (int j = i * i; j < 200; j += i) buf[j] = 0; } return (uint64_t)n; }
F(strings) { U; const char *s = "omnibus translates x86 and ARM"; uint64_t h = a; int n = 0; while (s[n]) { h = mix(h, (uint64_t)s[n]); buf[n] = (uint8_t)(s[n] - (s[n] >= 'a' && s[n] <= 'z' ? 32 : 0)); ++n; } return h + (uint64_t)n; }
F(memory_mix) { U; uint64_t *q = (uint64_t *)buf; uint32_t *w = (uint32_t *)buf; uint16_t *h = (uint16_t *)buf; for (int i = 0; i < 16; ++i) { q[i] += a ^ q[(i + 5) & 31]; w[40 + i] = (uint32_t)(w[i] * 3 + (uint32_t)b); h[100 + i] = (uint16_t)(h[i] ^ c); buf[250 - i] = (uint8_t)(buf[i] + (int8_t)buf[i + 1]); } return q[3] + w[41] + h[103]; }
struct node { uint32_t val, next; int16_t k; int8_t e[3]; };
F(struct_walk) { U; struct node t[12]; for (unsigned i = 0; i < 12; ++i) { t[i].val = (uint32_t)(a >> i); t[i].next = (i * 5 + 1) % 12; t[i].k = (int16_t)(b >> i); t[i].e[i % 3] = (int8_t)(c >> i); t[i].e[(i + 1) % 3] = 1; t[i].e[(i + 2) % 3] = -2; } uint64_t r = 0; for (unsigned i = 0, p = 0; i < 30; ++i, p = t[p].next) r = r * 31 + t[p].val + (uint64_t)t[p].k + (uint64_t)t[p].e[i % 3]; return r; }
static uint64_t op_add(uint64_t x, uint64_t y) { return x + y; }
static uint64_t op_xor(uint64_t x, uint64_t y) { return x ^ (y << 1); }
static uint64_t op_mul(uint64_t x, uint64_t y) { return x * (y | 1); }
static uint64_t (*volatile const ops[4])(uint64_t, uint64_t) = {op_add, op_xor, op_mul, op_add};
F(func_pointers) { U; uint64_t (*local)(uint64_t, uint64_t) = a & 1 ? op_xor : op_mul; __asm__ volatile("" : "+r"(local)); uint64_t r = c; for (int i = 0; i < 12; ++i) r = ops[(a >> (2 * i)) & 3](r, b + (uint64_t)i); return local(r, a); }
F(collatz) { U; uint64_t n = (a & 0xFFFF) + 1, s = 0; while (n != 1 && s < 300) { n = n & 1 ? 3 * n + 1 : n / 2; ++s; } return s; }
F(sha_mix) { U; uint32_t s[8]; for (int i = 0; i < 8; ++i) s[i] = ((uint32_t *)buf)[i]; for (int i = 0; i < 32; ++i) { uint32_t S1 = (s[4] >> 6 | s[4] << 26) ^ (s[4] >> 11 | s[4] << 21) ^ (s[4] >> 25 | s[4] << 7), ch = (s[4] & s[5]) ^ (~s[4] & s[6]), t1 = s[7] + S1 + ch + 0x428a2f98u + (uint32_t)a, S0 = (s[0] >> 2 | s[0] << 30) ^ (s[0] >> 13 | s[0] << 19), mj = (s[0] & s[1]) ^ (s[0] & s[2]) ^ (s[1] & s[2]); s[7] = s[6]; s[6] = s[5]; s[5] = s[4]; s[4] = s[3] + t1; s[3] = s[2]; s[2] = s[1]; s[1] = s[0]; s[0] = t1 + S0 + mj; } return (uint64_t)s[0] << 32 | s[4]; }
F(matrix) { U; int32_t m[4][4], n[4][4], r[4][4]; for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) { m[i][j] = (int8_t)buf[i * 4 + j]; n[i][j] = (int8_t)buf[16 + i * 4 + j]; } int64_t t = 0; for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) { r[i][j] = 0; for (int k = 0; k < 4; ++k) r[i][j] += m[i][k] * n[k][j]; t = t * 3 + r[i][j]; } return (uint64_t)t; }
F(atomics) { U; uint64_t *q = (uint64_t *)buf; uint32_t *w = (uint32_t *)(buf + 64); uint64_t r = __atomic_fetch_add(q, a, __ATOMIC_SEQ_CST); r = mix(r, __atomic_exchange_n(q + 1, b, __ATOMIC_SEQ_CST)); r = mix(r, __atomic_add_fetch(w, (uint32_t)c, __ATOMIC_SEQ_CST)); __atomic_or_fetch(q + 2, b, __ATOMIC_SEQ_CST); __atomic_fetch_and(w + 1, (uint32_t)a, __ATOMIC_SEQ_CST); uint64_t e = q[3]; r = mix(r, (uint64_t)__atomic_compare_exchange_n(q + 3, &e, c, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)); uint32_t f = w[3] + 1; r = mix(r, (uint64_t)__atomic_compare_exchange_n(w + 3, &f, 5, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)); __atomic_store_n(q + 5, a, __ATOMIC_RELEASE); return mix(r, f) + __atomic_load_n(q + 5, __ATOMIC_ACQUIRE); }
static uint32_t g_tab[8] = {3, 1, 4, 1, 5, 9, 2, 6}; static uint64_t g_sum;
F(globals) { U; g_sum = 0; for (int i = 0; i < 8; ++i) { g_tab[i] = g_tab[i] * 5 + 1; g_sum += g_tab[i] * (a >> i & 1); } uint64_t r = g_sum; for (int i = 0; i < 8; ++i) g_tab[i] = (g_tab[i] - 1) / 5; return r; }
F(ternaries) { U; uint64_t m = a > b ? a : b, n = (int64_t)a < (int64_t)c ? a : c; uint32_t k = (uint32_t)a < (uint32_t)b ? (uint32_t)a + 1 : (uint32_t)b; int64_t s = (int64_t)a < 0 ? -(int64_t)a : (int64_t)a; uint8_t z = (uint8_t)a > 9 ? (uint8_t)b : (uint8_t)c; return mix(mix(m, n), k) + (uint64_t)s + z; }
F(xorshift_loop) { U; a |= 1; for (int i = 0; i < 64; ++i) { a ^= a << 13; a ^= a >> 7; a ^= a << 17; b += a; } return a ^ b; }
F(bit_tests) { U; uint64_t r = 0; for (unsigned i = 0; i < 64; i += 3) { if (a >> i & 1) r |= 1ull << (63 - i); if (b & 1ull << i) r ^= 1ull << (i ^ 5); if ((uint32_t)c & 1u << (i & 31)) r &= ~(1ull << (i / 2)); } return r; }
static NOINLINE uint64_t nine(uint64_t a, uint32_t b, int16_t c, int8_t d, uint64_t e, int32_t f, uint8_t g, uint64_t h, uint64_t i) { return a + b * 2u + (uint64_t)c * 3 + (uint64_t)d * 5 + e * 7 + (uint64_t)f * 11 + g * 13u + h * 17 + i * 19; }
F(many_args) { U; return nine(a, (uint32_t)b, (int16_t)c, (int8_t)a, b ^ c, (int32_t)a, (uint8_t)b, c, a + b) + nine(c, 1, 2, 3, 4, 5, 6, 7, b); }
typedef uint64_t __attribute__((aligned(1))) un64; typedef uint32_t __attribute__((aligned(1))) un32;
F(unaligned) { U; *(un64 *)(buf + 3) += a; *(un32 *)(buf + 61) ^= (uint32_t)b; *(un64 *)(buf + 29) = *(un64 *)(buf + 5) + c; return *(un64 *)(buf + 58) + *(un32 *)(buf + 31); }

/* GNU C vectors: SSE2 / AVX2 on x86, NEON on ARM */
typedef uint32_t v4u __attribute__((vector_size(16))); typedef int32_t v4s __attribute__((vector_size(16)));
typedef uint64_t v2u __attribute__((vector_size(16))); typedef uint8_t v16u __attribute__((vector_size(16))); typedef uint16_t v8u __attribute__((vector_size(16)));
#define V(T, o) (*(T *)(buf + (o)))
F(vec_add32) { U; v4u k = {(uint32_t)a, (uint32_t)a, (uint32_t)a, (uint32_t)a}; for (int i = 0; i < 4; ++i) V(v4u, 128 + 16 * i) = V(v4u, 16 * i) + V(v4u, 64 + 16 * i) - k; return 0; }
F(vec_mix) { U; v2u x = V(v2u, 0), y = V(v2u, 16); x = (x & y) | (~x & V(v2u, 32)); y = (y ^ x) + V(v2u, 48); V(v2u, 64) = x; V(v2u, 80) = y - x; V(v8u, 96) = V(v8u, 0) + V(v8u, 32); V(v16u, 112) = V(v16u, 16) - V(v16u, 48); return x[0] ^ y[1]; }
F(vec_cmp) { U; v4s x = V(v4s, 0), y = V(v4s, 16); y[1] = x[1]; V(v4s, 32) = x == y; V(v4s, 48) = x > y; V(v4s, 64) = (x > y) & x; return 0; }
F(vec_sum) { U; v4u s = {0}; for (int i = 0; i < 8; ++i) s += V(v4u, 16 * i); return (uint64_t)s[0] + s[1] + s[2] + s[3]; }
F(vec_bytes) { U; v16u k = V(v16u, 0) == V(v16u, 1 * 16); V(v16u, 32) = k | V(v16u, 48); V(v16u, 64) = V(v16u, 0) + V(v16u, 16); v2u z = {a, b}; V(v2u, 80) = z; return z[1] + V(v2u, 64)[0]; }
F(vec_shift) { U; V(v4u, 32) = V(v4u, 0) << 5; V(v4u, 48) = V(v4u, 16) >> 9; V(v4s, 64) = V(v4s, 0) >> 3; V(v2u, 80) = V(v2u, 0) >> 33; V(v8u, 96) = V(v8u, 0) << 7; return 0; }

typedef union { double d; uint64_t u; } du; typedef union { float f; uint32_t u; } fu;
static inline double num(uint64_t x) { return (double)(int64_t)(x >> 20) / 1024.0 - 1e9; }
static inline uint64_t ub(double d) { du x = {.d = d}; return x.u; }
F(fp_arith) { U; double x = num(a), y = num(b), z = num(c); double r = x * y; r -= z / (y + 0.5); r += -x; r = r * 1.25 + (z - 3.0); return ub(r) ^ ub(__builtin_fabs(z)) ^ ub(__builtin_sqrt(__builtin_fabs(x))); }
F(fp_compare) { U; double x = num(a), y = num(b), n = __builtin_nan(""); if (c & 1) y = x; if ((c & 6) == 6) y = n; uint64_t r = 0; P(x < y); P(x <= y); P(x > y); P(x >= y); P(x == y); P(x != y); P(__builtin_isunordered(x, y)); r = r * 8 + (x < y ? 1u : x > y ? 2u : 3u); return r; }
F(fp_convert) { U; double x = num(a); uint64_t r = (uint64_t)(int64_t)x; r = mix(r, (uint64_t)(int64_t)(int32_t)(x / 16.0)); r = mix(r, ub((double)(int32_t)b)); r = mix(r, ub((double)(uint32_t)c)); r = mix(r, ub((double)(int64_t)b)); fu f = {.f = (float)x}; r = mix(r, f.u); return mix(r, ub((double)f.f * 3.0)); }
F(fp_newton) { U; double v = (double)(a >> 40) + 2.0, x = v; for (int i = 0; i < 40; ++i) x = 0.5 * (x + v / x); double e = 1, t = 1; for (int i = 1; i < 18; ++i) { t /= i; e += t; } return ub(x) + ub(e); }
F(fp_float32) { U; float x = (float)(int32_t)a, y = (float)(int32_t)b * 0.001f, s = 0; float *p = (float *)buf; for (int i = 0; i < 8; ++i) { p[i] = x * (float)i + y; s += p[i] / (float)(i + 1); } fu r = {.f = s}; return r.u; }
F(fp_minmax) { U; double x = num(a), y = num(b); double lo = x < y ? x : y, hi = x > y ? x : y; return ub(lo) ^ (ub(hi) << 1); }
typedef double v2d __attribute__((vector_size(16))); typedef float v4f __attribute__((vector_size(16)));
F(fp_vec) { U; v2d x = {num(a), num(b)}, y = {num(c), 2.5}; x = x * y + y; x = x / (y - 0.25); V(v2d, 32) = x; v4f p = {1.5f, (float)(int32_t)a, 3.0f, -2.0f}, q = {2.0f, 0.5f, (float)(int32_t)b, 7.0f}; p = p * q - q; V(v4f, 64) = p; return ub(x[0] + x[1]); }
#if defined(_WIN32)
double sqrt(double x) { double r; __asm__("sqrtsd %1, %0" : "=x"(r) : "x"(x)); return r; }
int __popcountdi2(int64_t v) { uint64_t x = (uint64_t)v; int n = 0; while (x) { x &= x - 1; ++n; } return n; }
int __stdcall DllMain(void *h, unsigned r, void *p) { (void)h; (void)r; (void)p; return 1; }
int _fltused;
#endif
