#include "jit_cache.hpp"
#include <array>
#include <cassert>
#include <iostream>

int main() {
    using namespace omnibus::compiler;
    DynamicJITCache jit;
    constexpr std::array<uint8_t, 4> x86_fn = {0x48, 0x01, 0xD8, 0xC3};
    const auto& e1 = jit.lookup_or_translate(SourceISA::X86_64, 0xFFFF800000104020ULL, x86_fn);
    assert(e1.hit_count == 1 && jit.size() == 1);
    const auto& e2 = jit.lookup_or_translate(SourceISA::X86_64, 0xFFFF800000104020ULL, x86_fn);
    assert(e2.hit_count == 2);
    assert(jit.invalidate_guest_page(0xFFFF800000104500ULL) == 1 && jit.size() == 0);
    std::cout << "[PASS] DynamicJITCache: Translation caching and SMC page invalidation verified.\n";
    return 0;
}
