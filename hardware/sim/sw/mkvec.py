#!/usr/bin/env python3
"""Writes a random program over the vector subset. The same ELF runs on QEMU and on the RTL and
prints a running hash of the register file; the two logs must be identical."""
import random, sys
r = random.Random(int(sys.argv[1]))
N = 500
out = ['#include "omni.h"', 'static uint64_t mem[256] __attribute__((aligned(64)));',
       'static uint64_t h = 1469598103934665603ull;',
       'static void mix(const uint64_t *p, int n) { for (int i = 0; i < n; ++i) h = (h ^ p[i]) * 1099511628211ull; }',
       'static uint64_t regs[8];',
       '__attribute__((noinline)) static void dump(void) {',
       '    static uint64_t v[8] __attribute__((aligned(64)));']
for i in range(32):
    out.append(f'    __asm__ volatile("vsetvli t0, x0, e64, m1, tu, mu\\n vse64.v v{i}, (%0)" :: "r"(v) : "t0", "memory"); mix(v, 8);')
out += ['}', 'int main(int hart) {', '    if (hart) return 0;', '    uint64_t s = 42;',
        '    for (int i = 0; i < 256; ++i) mem[i] = rnd(&s) & (i % 5 ? ~0ull : 0x00ff00000000ffffull);',
        '    for (int i = 0; i < 8; ++i) regs[i] = rnd(&s) >> (i * 7);', '    uint64_t t;']
for i in range(32):
    out.append(f'    __asm__ volatile("vsetvli t0, x0, e64, m1, tu, mu\\n vle64.v v{i}, (%0)" :: "r"(mem + {i * 7}) : "t0");')
VV = 'vadd vsub vminu vmin vmaxu vmax vand vor vxor vsll vsrl vsra vmseq vmslt vmul vmsne vmsltu vmsleu vmsle'.split()
VX = VV + 'vrsub vslideup vslidedown vmsgtu vmsgt'.split()
VI = 'vadd vand vor vxor vsll vsrl vsra vmseq vrsub vslideup vslidedown vmsne vmsleu vmsle vmsgtu vmsgt'.split() + ['vsll', 'vsrl', 'vsra'] * 3      # amounts 16-31 only matter at e64
for k in range(N):
    sew = r.choice([8, 16, 32, 64]); vlmax = 512 // sew
    vl = r.choice([vlmax, vlmax, r.randint(0, vlmax), r.randint(0, vlmax)])
    d, a, b = (r.randrange(32) for _ in range(3))
    kind = r.choice(list(range(14)) + [6, 6])
    c = f'vsetvli t0, %0, e{sew}, m1, tu, mu\\n '
    if kind <= 3: c += f'{r.choice(VV)}.vv v{d}, v{a}, v{b}'
    elif kind <= 5:
        op = r.choice(VX)
        if op == 'vslideup' and d == a: a = (a + 1) % 32
        c += (f'andi t1, %1, 15\\n {op}.vx v{d}, v{a}, t1' if 'slide' in op else f'{op}.vx v{d}, v{a}, %1')
    elif kind == 6:
        op = r.choice(VI)
        if op == 'vslideup' and d == a: a = (a + 1) % 32
        imm = r.randint(0, 31) if op in ('vsll', 'vsrl', 'vsra', 'vslideup', 'vslidedown') else r.randint(-16, 15)
        c += f'{op}.vi v{d}, v{a}, {imm}'
    elif kind == 7: c += r.choice([f'vmv.v.v v{d}, v{a}', f'vmv.v.x v{d}, %1', f'vmv.v.i v{d}, {r.randint(-16, 15)}', f'vmv.s.x v{d}, %1'])
    elif kind == 8:
        d = d or 1
        c += r.choice([f'vmerge.vvm v{d}, v{a}, v{b}, v0', f'vmerge.vxm v{d}, v{a}, %1, v0', f'vmerge.vim v{d}, v{a}, {r.randint(-16, 15)}, v0'])
    elif kind == 9:
        # vl = 0 must leave vd alone (RVV 1.0, 14.0); QEMU 8.2 writes it, so that case is not compared.
        vl = vl or 1
        c += f'vredsum.vs v{d}, v{a}, v{b}'
    elif kind == 12:
        while a == d: a = (a + 1) % 32
        while b == d: b = (b + 1) % 32
        c += f'vand.vi v{b}, v{b}, 15\\n vrgather.vv v{d}, v{a}, v{b}'
    elif kind == 13:
        f = r.choice([f for f in (2, 4, 8) if sew // f >= 8] or [0])
        while a == d: a = (a + 1) % 32
        c += f'v{r.choice("zs")}ext.vf{f} v{d}, v{a}' if f else 'nop'
    elif kind == 10:
        e = r.choice([e for e in (8, 16, 32, 64) if e <= sew])
        c += f'vle{e}.v v{d}, (%2)'
    else:
        e = r.choice([e for e in (8, 16, 32, 64) if e <= sew])
        c += f'vse{e}.v v{d}, (%2)'
    al = 8
    addr = r.randrange(0, 1984 - 64, al)
    out.append(f'    __asm__ volatile("{c}\\n vmv.x.s %3, v{a}" :: "r"({vl}ul), "r"(regs[{r.randrange(8)}]), "r"((char *)mem + {addr}), "r"(0ul) : "t0", "t1", "memory");'
               .replace('" :: "r"', '" : : "r"').replace('\\n vmv.x.s %3, v' + str(a), ''))
    out.append(f'    __asm__ volatile("vmv.x.s %0, v{a}" : "=r"(t)); h = (h ^ t) * 1099511628211ull;')
    if k % 25 == 24: out.append('    dump(); mix(mem, 256); put_hex(h); put_str("\\n");')
out += ['    put_str("[PASS] vector program\\n");', '    return 0;', '}']
print('\n'.join(out))
