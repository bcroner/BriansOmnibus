#include "check.hpp"
#include "jit_cache.hpp"
#include <array>

using namespace omnibus::compiler;

int main() {
    DynamicJITCache jit;
    constexpr std::array<uint8_t, 4> add_ret = {0x48, 0x01, 0xD8, 0xC3};        // add rax, rbx; ret
    constexpr uint64_t pc = 0xFFFF800000104020ULL;
    const auto& e = jit.lookup_or_translate(SourceISA::X86_64, pc, add_ret);
    CHECK(e.problems.empty() && e.use_count == 1 && jit.misses() == 1);
    CHECK(&jit.lookup_or_translate(SourceISA::X86_64, pc, add_ret) == &e && jit.hits() == 1);
    CHECK(jit.invalidate_guest_page(pc + 0x1000) == 0);
    CHECK(jit.invalidate_guest_page(0xFFFF800000104500ULL) == 1 && jit.size() == 0);

    // A block that straddles two pages goes when either page is written, and only once.
    for (uint64_t written : {0x5000ULL, 0x6FF8ULL}) {
        (void)jit.lookup_or_translate(SourceISA::X86_64, 0x5FFE, add_ret);
        CHECK(jit.contains(0x5FFE));
        CHECK(jit.invalidate_guest_page(written) == 1 && jit.size() == 0);
        CHECK(jit.invalidate_guest_page(0x5000) == 0 && jit.invalidate_guest_page(0x6000) == 0);
    }
    // The same address translated for another ISA replaces the old entry.
    constexpr std::array<uint8_t, 8> arm = {0x00, 0x00, 0x01, 0x8B, 0xC0, 0x03, 0x5F, 0xD6};    // add x0, x0, x1; ret
    (void)jit.lookup_or_translate(SourceISA::X86_64, 0x9000, add_ret);
    CHECK(jit.lookup_or_translate(SourceISA::ARM64, 0x9000, arm).isa == SourceISA::ARM64 && jit.size() == 1);
    CHECK(jit.invalidate_guest_page(0x9000) == 1);
    std::puts("[PASS] DynamicJITCache");
}
