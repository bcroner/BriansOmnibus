// What the end-to-end tests cannot see: decoding limits, refusal of unknown code, encodings.
#include "check.hpp"
#include "lifter.hpp"
#include <random>

using namespace omnibus::compiler;

static bool has(const LiftedBlock& b, uint32_t w) { for (uint32_t c : b.rv64_code) if (c == w) return true; return false; }

int main() {
    const std::vector<uint8_t> x86 = {0x48, 0x01, 0xD8, 0x72, 0xFB, 0xC3};               // l: add rax, rbx; jc l; ret
    auto hw = MultiISALifter{}.lift(SourceISA::X86_64, 0x1000, x86);
    CHECK(hw.problems.empty());
    CHECK(has(hw, 0x00B5050B));                                                          // add.f x10, x10, x11 (custom-0)
    CHECK(has(hw, 0x8000D073) && has(hw, 0x80005073));                                   // csrwi 0x800, 1 ... csrwi 0x800, 0
    auto sw = MultiISALifter{LiftOptions::portable()}.lift(SourceISA::X86_64, 0x1000, x86);
    CHECK(sw.problems.empty() && sw.rv64_code.size() > hw.rv64_code.size());
    for (uint32_t w : sw.rv64_code) CHECK((w & 0x7F) != 0x0B && (w & 0x707F) != 0x5073);  // nothing custom in portable code

    // Flags nobody reads cost nothing: a dead ADD is one plain instruction.
    const std::vector<uint8_t> dead = {0x48, 0x01, 0xD8, 0x48, 0x31, 0xC9, 0xC3};         // add rax, rbx; xor rcx, rcx; ret
    CHECK(has(MultiISALifter{LiftOptions::portable()}.lift(SourceISA::X86_64, 0, dead), 0x00B50533));

    // Unknown instructions are reported and become EBREAK; they are never dropped.
    for (auto [isa, code] : {std::pair{SourceISA::X86_64, std::vector<uint8_t>{0x0F, 0xA2, 0xC3}},          // cpuid
                             std::pair{SourceISA::X86_64, std::vector<uint8_t>{0x64, 0x48, 0x8B, 0x00, 0xC3}},   // fs: load
                             std::pair{SourceISA::ARM64, std::vector<uint8_t>{0x00, 0x00, 0x38, 0xD5, 0xC0, 0x03, 0x5F, 0xD6}}}) {   // mrs
        auto b = MultiISALifter{}.lift(isa, 0x4000, code);
        CHECK(b.problems.size() == 1 && has(b, 0x00100073));
    }
    // A jump out of the supplied bytes is reported too.
    CHECK(MultiISALifter{}.lift(SourceISA::X86_64, 0, std::vector<uint8_t>{0xEB, 0x40}).problems.size() == 1);

    // Random bytes: must finish or throw std::exception, never crash or hang.
    std::mt19937 rng(1);
    for (int i = 0; i < 20000; ++i) {
        std::vector<uint8_t> junk(1 + rng() % 40);
        for (auto& c : junk) c = static_cast<uint8_t>(rng());
        try { (void)MultiISALifter{i & 1 ? LiftOptions{} : LiftOptions::portable()}.lift(i & 2 ? SourceISA::X86_64 : SourceISA::ARM64, 0x7000, junk); }
        catch (const std::runtime_error&) {}
    }

    // Constant materialisation, checked by evaluating the emitted instructions.
    for (int i = 0; i < 20000; ++i) {
        uint64_t v = (static_cast<uint64_t>(rng()) << 32 | rng()) >> (rng() % 64) << (rng() % 40);
        if (i % 3 == 0) v = ~v;
        if (i % 7 == 0) v = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v)));
        Rv64Asm a;
        a.li(5, v);
        uint64_t r = 0;
        for (uint32_t w : a.finish().code) {
            auto imm = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(w)) >> 20);
            if ((w & 0x7F) == 0x37) r = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(w & 0xFFFFF000)));
            else if ((w & 0x707F) == 0x13) r = ((w >> 15 & 31) ? r : 0) + imm;
            else if ((w & 0x707F) == 0x1B) r = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(r + imm)));
            else if ((w & 0x707F) == 0x1013) r <<= (w >> 20 & 63);
            else CHECK(!"unexpected instruction in li");
        }
        CHECK(r == v);
    }
    std::puts("[PASS] lifter");
}
