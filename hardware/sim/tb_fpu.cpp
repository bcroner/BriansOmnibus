// The floating-point unit alone, fed a new operation every cycle it will take one, against the
// host's own arithmetic. Checks every result, its flags, its tag and that results keep order.
// The host has no "nearest, ties to max magnitude" mode; the QEMU comparison (rtl.float) covers it.
#include "Vomnibus_fpu.h"
#include "verilated.h"
#include "check.hpp"
#include <cfenv>
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <memory>
#include <random>

static std::mt19937_64 rng(1);
template <class T, class F> static T bits(F v) { T t; static_assert(sizeof t == sizeof v); std::memcpy(&t, &v, sizeof t); return t; }

// Values that reach every path: specials, subnormals, extremes, neighbours of one, few-bit values.
static uint64_t gen(bool d) {
    const int mb = d ? 52 : 23, eb = d ? 11 : 8, bias = (1 << (eb - 1)) - 1;
    uint64_t m = rng() & ((1ull << mb) - 1), s = rng() & 1, e = 0;
    switch (rng() % 8) {
        case 0: m = (rng() & 1) ? 0 : 1ull << (rng() % mb); e = (rng() & 1) ? 0 : (1u << eb) - 1; break;
        case 1: e = 0; m >>= rng() % mb; break;
        case 2: e = rng() % 4; break;
        case 3: e = (1u << eb) - 2 - rng() % 3; break;
        case 4: e = uint64_t(bias) - 2 + rng() % 5; if (rng() & 1) m = (rng() & 1) ? m & 3 : ~m & ((1ull << mb) - 1) & ~3ull; break;
        case 5: e = uint64_t(bias) + rng() % 70; if (rng() & 1) m &= ~0ull << (rng() % mb); break;
        case 6: e = uint64_t(bias) - 40 + rng() % 80; break;
        default: e = rng() & ((1u << eb) - 1); break;
    }
    uint64_t v = s << (mb + eb) | e << mb | (m & ((1ull << mb) - 1));
    return d ? v : v | 0xFFFFFFFF00000000ull;
}

struct Expect { uint32_t op; unsigned rm, tag, flags; uint64_t a, b, c, res; };
static unsigned host_flags() {
    int f = std::fetestexcept(FE_ALL_EXCEPT);
    return (f & FE_INVALID ? 16u : 0) | (f & FE_DIVBYZERO ? 8u : 0) | (f & FE_OVERFLOW ? 4u : 0) | (f & FE_UNDERFLOW ? 2u : 0) | (f & FE_INEXACT ? 1u : 0);
}
template <class F, class U> static uint64_t box(F r) {
    if (r != r) return sizeof(F) == 8 ? 0x7FF8000000000000ull : 0xFFFFFFFF7FC00000ull;
    return sizeof(F) == 8 ? uint64_t(bits<U>(r)) : 0xFFFFFFFF00000000ull | bits<U>(r);
}
template <class F, class U> static uint64_t arith(int k, uint64_t a, uint64_t b, uint64_t c) {
    volatile F x = bits<F>(U(a)), y = bits<F>(U(b)), z = bits<F>(U(c)), r = 0;
    switch (k) {
        case 0: r = x + y; break;
        case 1: r = x - y; break;
        case 2: r = x * y; break;
        case 3: r = x / y; break;
        case 4: r = std::sqrt(F(x)); break;
        case 5: r = std::fma(F(x), F(y), F(z)); break;
        default: r = std::fma(-F(x), F(y), -F(z)); break;                          // FNMADD
    }
    return box<F, U>(r);
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    auto t = std::make_unique<Vomnibus_fpu>();
    auto tick = [&] { t->clk = 1; t->eval(); t->clk = 0; t->eval(); };
    t->clk = 0; t->rst_n = 0; t->valid_i = 0; t->early_i = 0; t->eval(); tick(); t->rst_n = 1; t->eval();

    static const int host_rm[4] = {FE_TONEAREST, FE_TOWARDZERO, FE_DOWNWARD, FE_UPWARD};
    std::deque<Expect> q;
    long sent = 0, got = 0, bad = 0, streak = 0, best = 0;
    const long total = 1'500'000;
    Expect next{}; bool have = false;
    for (long cyc = 0; got < total && cyc < total * 80; ++cyc) {
        if (!have && sent < total && rng() % 16) {
            bool d = rng() & 1;
            int k = int(rng() % 7);
            if ((k == 3 || k == 4) && rng() % 8) k = 5;                       // most of the time, stream
            uint32_t opc = k == 5 ? 0x43 : k == 6 ? 0x4F : 0x53;
            static const uint32_t f5[] = {0, 1, 2, 3, 11};
            uint32_t op = opc | uint32_t(d) << 25 | (k < 5 ? f5[k] << 27 : 0);
            next = {op, unsigned(rng() % 4), unsigned(rng() & 127), 0, gen(d), gen(d), gen(d), 0};
            if (rng() % 8 == 0) next.b = next.a ^ (rng() & 3) ^ (d ? (rng() & 1) << 63 : (rng() & 1) << 31);      // cancellation
            std::fesetround(host_rm[next.rm]); std::feclearexcept(FE_ALL_EXCEPT);
            next.res = d ? arith<double, uint64_t>(k, next.a, next.b, next.c) : arith<float, uint32_t>(k, next.a, next.b, next.c);
            next.flags = host_flags();
            // infinity * zero + quiet NaN: invalid on RISC-V, left to the implementation by IEEE 754
            auto mag = [&](uint64_t v) { return d ? v << 1 : uint64_t(uint32_t(v) << 1); };
            const uint64_t inf = d ? 0xFFE0000000000000ull : 0xFF000000ull;
            if (k >= 5 && ((mag(next.a) == inf && mag(next.b) == 0) || (mag(next.a) == 0 && mag(next.b) == inf))) next.flags = 16;
            std::fesetround(FE_TONEAREST);
            have = true;
        }
        t->valid_i = have;
        if (have) { t->op_i = next.op; t->rm_i = next.rm; t->tag_i = next.tag; t->a_i = next.a; t->b_i = next.b; t->c_i = next.c; t->x_i = 0; }
        t->eval();
        if (have && t->ready_o) { q.push_back(next); have = false; ++sent; }
        tick();
        if (t->valid_o) {
            CHECK(!q.empty());
            Expect e = q.front(); q.pop_front(); ++got;
            best = std::max(best, ++streak);
            if (t->result_o != e.res || t->flags_o != e.flags || t->tag_o != e.tag) {
                if (++bad <= 10) std::printf("op %08x rm %u a %016llx b %016llx c %016llx\n   rtl %016llx %02x tag %u, expected %016llx %02x tag %u\n", e.op, e.rm,
                    (unsigned long long)e.a, (unsigned long long)e.b, (unsigned long long)e.c, (unsigned long long)t->result_o, unsigned(t->flags_o), unsigned(t->tag_o),
                    (unsigned long long)e.res, e.flags, e.tag);
            }
        } else streak = 0;
    }
    std::printf("%ld operations, %ld wrong, longest run of back-to-back results %ld\n", got, bad, best);
    CHECK(got == total);
    CHECK(bad == 0);
    CHECK(best > 20);                                                          // one result per cycle, not one per latency
    t->final();
    return 0;
}
