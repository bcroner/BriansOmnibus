#!/usr/bin/env python3
"""Writes a random floating-point program, scalar and vector. The same ELF runs on QEMU and on the
RTL and prints a hash of every result and of fflags after each group; the logs must be identical."""
import random, sys
r = random.Random(int(sys.argv[1]))
RM = ['rne', 'rtz', 'rdn', 'rup', 'rmm', 'dyn']
ROUNDS = 24

scalar = []                     # (name, asm); operands ft0-ft2 and t0, result in ft3 or t1
for f in 'sd':
    for op in ('fadd', 'fsub', 'fmul', 'fdiv'): scalar += [(f'{op}.{f}', f'{op}.{f} ft3, ft0, ft1, {m}') for m in RM]
    scalar += [(f'fsqrt.{f}', f'fsqrt.{f} ft3, ft0, {m}') for m in RM]
    for op in ('fmadd', 'fmsub', 'fnmadd', 'fnmsub'): scalar += [(f'{op}.{f}', f'{op}.{f} ft3, ft0, ft1, ft2, {m}') for m in RM]
    for op in ('fsgnj', 'fsgnjn', 'fsgnjx', 'fmin', 'fmax'): scalar.append((f'{op}.{f}', f'{op}.{f} ft3, ft0, ft1'))
    for op in ('feq', 'flt', 'fle'): scalar.append((f'{op}.{f}', f'{op}.{f} t1, ft0, ft1'))
    scalar.append((f'fclass.{f}', f'fclass.{f} t1, ft0'))
    for i in ('w', 'wu', 'l', 'lu'):
        scalar += [(f'fcvt.{i}.{f}', f'fcvt.{i}.{f} t1, ft0, {m}') for m in RM]
        scalar += [(f'fcvt.{f}.{i}', f'fcvt.{f}.{i} ft3, t0' + ('' if f == 'd' and i in ('w', 'wu') else f', {m}')) for m in RM]
scalar += [('fcvt.s.d', f'fcvt.s.d ft3, ft0, {m}') for m in RM]
scalar += [('fcvt.d.s', 'fcvt.d.s ft3, ft0'), ('fmv.x.w', 'fmv.x.w t1, ft0'), ('fmv.x.d', 'fmv.x.d t1, ft0'), ('fmv.w.x', 'fmv.w.x ft3, t0'), ('fmv.d.x', 'fmv.d.x ft3, t0')]

vector = []
def V(kind, *ops):
    for op in ops:
        for sew in (32, 64):
            vlmax = 512 // sew
            for _ in range(2):
                d, a, b = r.randrange(1, 32), r.randrange(32), r.randrange(32)
                vl = r.choice([vlmax, vlmax, r.randint(0, vlmax)])
                rm = r.randrange(5)
                ins = {'vv': f'{op}.vv v{d}, v{a}, v{b}', 'vf': f'{op}.vf v{d}, v{a}, ft0',
                       'mvv': f'{op}.vv v{d}, v{b}, v{a}', 'mvf': f'{op}.vf v{d}, ft0, v{a}',
                       'v': f'{op} v{d}, v{a}', 'merge': f'vfmerge.vfm v{d}, v{a}, ft0, v0',
                       'splat': f'vfmv.v.f v{d}, ft0', 'sf': f'vfmv.s.f v{d}, ft0', 'fs': f'vfmv.f.s ft3, v{a}'}[kind]
                vector.append((sew, vl, rm, d, ins))
arith = ('vfadd', 'vfsub', 'vfmul', 'vfdiv', 'vfmin', 'vfmax', 'vfsgnj', 'vfsgnjn', 'vfsgnjx', 'vmfeq', 'vmfne', 'vmflt', 'vmfle')
fused = ('vfmacc', 'vfnmacc', 'vfmsac', 'vfnmsac', 'vfmadd', 'vfnmadd', 'vfmsub', 'vfnmsub')
V('vv', *arith); V('vf', *arith, 'vfrsub', 'vfrdiv', 'vmfgt', 'vmfge'); V('mvv', *fused); V('mvf', *fused)
V('v', 'vfsqrt.v', 'vfclass.v', 'vfcvt.xu.f.v', 'vfcvt.x.f.v', 'vfcvt.rtz.xu.f.v', 'vfcvt.rtz.x.f.v', 'vfcvt.f.xu.v', 'vfcvt.f.x.v')
V('merge', ''); V('splat', ''); V('sf', ''); V('fs', '')
r.shuffle(vector)

print('''#include "omni.h"
static uint64_t seed = %d, h = 1469598103934665603ull;
static void mix(uint64_t v) { h = (h ^ v) * 1099511628211ull; }
static uint64_t dbl(void) {
    static const uint64_t e[] = {0, 1, 0xFFFFFFFFFFFFFull, 0x10000000000000ull, 0x3FF0000000000000ull, 0x3FEFFFFFFFFFFFFFull, 0x7FEFFFFFFFFFFFFFull,
        0x7FF0000000000000ull, 0x7FF8000000000000ull, 0x7FF0000000000001ull, 0x43E0000000000000ull, 0x41E0000000000000ull, 0x41DFFFFFFFC00000ull, 0x36A0000000000000ull, 0x380FFFFFE0000000ull};
    uint64_t a = rnd(&seed), b = rnd(&seed);
    switch (a & 7) {
        case 0: case 1: return e[(a >> 8) %% 15] | (b << 63);
        case 2: return b;
        case 3: return (b & 0x800FFFFFFFFFFFFFull) | (uint64_t)(1023 - 60 + ((a >> 8) %% 130)) << 52;
        case 4: return (b & 0x8000000000000000ull) | (b & 0xFFFFFFFFFFFFFull) >> ((a >> 8) & 63);           // subnormal
        case 5: return (b & 0x8000000000000000ull) | (uint64_t)(1023 + ((a >> 8) & 63)) << 52 | (b & 0xF) << 48;   // few bits: ties and exact results
        default: return (b & 0x800FFFFFFFFFFFFFull) | (uint64_t)(1020 + ((a >> 8) & 7)) << 52;
    }
}
static uint32_t flt(void) {
    static const uint32_t e[] = {0, 1, 0x7FFFFF, 0x800000, 0x3F800000, 0x3F7FFFFF, 0x7F7FFFFF, 0x7F800000, 0x7FC00000, 0x7F800001, 0x5F000000, 0x4F000000, 0x4EFFFFFF};
    uint64_t a = rnd(&seed), b = rnd(&seed);
    switch (a & 7) {
        case 0: case 1: return e[(a >> 8) %% 13] | (uint32_t)(b << 31);
        case 2: return (uint32_t)b;
        case 3: return ((uint32_t)b & 0x807FFFFF) | (uint32_t)(127 - 30 + ((a >> 8) %% 70)) << 23;
        case 4: return ((uint32_t)b & 0x80000000) | ((uint32_t)b & 0x7FFFFF) >> ((a >> 8) & 31);
        case 5: return ((uint32_t)b & 0x80000000) | (uint32_t)(127 + ((a >> 8) & 31)) << 23 | ((uint32_t)b & 0xF) << 19;
        default: return ((uint32_t)b & 0x807FFFFF) | (uint32_t)(124 + ((a >> 8) & 7)) << 23;
    }
}
static uint64_t boxed(void) { uint64_t v = flt(); return rnd(&seed) %% 16 ? v | 0xFFFFFFFF00000000ull : v; }   // sometimes not a valid single
static uint64_t vm[8] __attribute__((aligned(64))), out[40];
static void fill(int single) { for (int i = 0; i < 8; ++i) vm[i] = single ? flt() | (uint64_t)flt() << 32 : dbl(); }
static void show(const char *n) { put_str(n); put_str(" "); put_hex(h); put_str("\\n"); }
int main(int hart) {
    if (hart) return 0;
    uint64_t a, b, c, x, f, i, fl;''' % (int(sys.argv[1]) * 7919 + 1))
last = None
for name, asm in scalar:
    if last and name != last: print(f'    show("{last}");')
    last = name
    single = '.s' in name and name != 'fcvt.s.d' or name in ('fmv.x.w',)
    g = 'boxed()' if single and not name.startswith('fcvt.s') else 'dbl()'
    print(f'''    for (int k = 0; k < {ROUNDS}; ++k) {{
        a = {g}; b = {g}; c = {g}; x = rnd(&seed) >> (rnd(&seed) & 63); if (k & 1) x = -x; csr_write(fcsr, (k % 5) << 5);
        __asm__ volatile("fmv.d.x ft0, %3\\n fmv.d.x ft1, %4\\n fmv.d.x ft2, %5\\n mv t0, %6\\n li t1, 0\\n fmv.d.x ft3, x0\\n {asm}\\n fmv.x.d %0, ft3\\n mv %1, t1\\n csrr %2, fflags"
            : "=&r"(f), "=&r"(i), "=&r"(fl) : "r"(a), "r"(b), "r"(c), "r"(x) : "t0", "t1", "ft0", "ft1", "ft2", "ft3");
        mix(f); mix(i); mix(fl); }}''')
print(f'    show("{last}");')
for i in range(32):
    print(f'    fill({i} & 1); __asm__ volatile("vsetivli x0, 8, e64, m1, tu, mu\\n vle64.v v{i}, (%0)" :: "r"(vm) : "memory");')
for k, (sew, vl, rm, d, ins) in enumerate(vector):
    s = int(sew == 32)
    a, b = r.sample(range(1, 32), 2)          # keep fresh operands coming
    print(f'''    fill({s}); __asm__ volatile("vsetivli x0, 8, e64, m1, tu, mu\\n vle64.v v{a}, (%0)" :: "r"(vm) : "memory");
    a = {'boxed()' if s else 'dbl()'}; csr_write(fcsr, {rm} << 5);
    __asm__ volatile("fmv.d.x ft0, %2\\n fmv.d.x ft3, x0\\n vsetivli x0, {vl}, e{sew}, m1, tu, mu\\n {ins}\\n csrr %1, fflags\\n fmv.x.d %0, ft3\\n vsetivli x0, 8, e64, m1, tu, mu\\n vse64.v v{d}, (%3)"
        : "=&r"(f), "=&r"(fl) : "r"(a), "r"(vm) : "ft0", "ft3", "memory");
    mix(f); mix(fl); for (int j = 0; j < 8; ++j) mix(vm[j]); show("{ins} e{sew} vl{vl}");''')
# Dependent instruction streams on six FP registers: every hazard between the FP pipeline, loads,
# stores, integer results, vector operands and fflags reads. Two integer registers feed the checksum.
F = [f'ft{i}' for i in range(6)]
def stream(n):
    out = []
    for _ in range(n):
        d, a, b, c = (r.choice(F) for _ in range(4)); k = r.randrange(26); off = 8 * r.randrange(8); t = r.choice(('t1', 't2'))
        p = r.choice('dddds')
        if k < 9:    out.append(f"{r.choice(('fadd', 'fsub', 'fmul', 'fadd', 'fmul', 'fmin', 'fsgnjx'))}.{p} {d}, {a}, {b}")
        elif k < 13: out.append(f"{r.choice(('fmadd', 'fmsub', 'fnmadd', 'fnmsub'))}.{p} {d}, {a}, {b}, {c}")
        elif k < 14: out.append(r.choice((f'fdiv.{p} {d}, {a}, {b}', f'fsqrt.{p} {d}, {a}')))
        elif k < 18: out.append(f'fld {d}, {off}(%0)')
        elif k < 20: out.append(f'fsd {a}, {off}(%1)')
        elif k < 21: out.append(f'flw {d}, {off}(%0)')
        elif k < 23: out.append(r.choice((f'feq.d t0, {a}, {b}', f'flt.d t0, {a}, {b}', f'fcvt.l.d t0, {a}', f'fclass.d t0, {a}', f'fmv.x.d t0, {a}'))); out.append(f'add {t}, {t}, t0')
        elif k < 24: out.append(f'fcvt.d.l {d}, {t}')
        elif k < 25: out += ['csrr t0, fflags', f'add {t}, {t}, t0']
        else:        out.append(r.choice((f'vfadd.vf v2, v2, {a}', f'vfmv.f.s {d}, v2', f'vfmv.s.f v2, {a}', f'vfmacc.vv v3, v2, v1')))
    return out
for k in range(40):
    body = '\\n '.join([f'fld {f}, {8 * i}(%0)' for i, f in enumerate(F)] + stream(60) + [f'fsd {f}, {64 + 8 * i}(%1)' for i, f in enumerate(F)]
                       + ['sd t1, 112(%1)', 'sd t2, 120(%1)', 'csrr t0, fflags', 'sd t0, 128(%1)', 'addi t0, %1, 136', 'vse64.v v2, (t0)', 'addi t0, %1, 200', 'vse64.v v3, (t0)'])
    print(f'''    fill(0); csr_write(fcsr, {r.randrange(5)} << 5); for (int j = 0; j < 40; ++j) out[j] = 0;
    __asm__ volatile("li t1, 0\\n li t2, 0\\n vsetivli x0, 8, e64, m1, tu, mu\\n vle64.v v1, (%0)\\n vle64.v v2, (%0)\\n vle64.v v3, (%0)\\n {body}"
        :: "r"(vm), "r"(out) : "t0", "t1", "t2", "ft0", "ft1", "ft2", "ft3", "ft4", "ft5", "memory");
    for (int j = 0; j < 33; ++j) mix(out[j]); show("stream {k}");''')
print('    put_str("[PASS] floating-point program\\n");\n    return 0;\n}')
