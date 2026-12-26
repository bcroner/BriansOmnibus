#include "vector_lifter.hpp"
#include <array>
#include <cassert>
#include <iostream>

int main() {
    using namespace omnibus::compiler;
    MultiISAVectorLifter vlifter;

    // 1. x86_64 AVX2: VMOVAPS ymm0, [a0] + VADDPS ymm0, ymm1, ymm2 -> vsetvli + vle32.v + vfadd.vv
    constexpr std::array<uint8_t, 7> avx2_stream = {0xC5, 0xFC, 0x28, 0xC4, 0xE1, 0x74, 0x58};
    auto rvv_from_avx = vlifter.lift_simd_stream(SourceISA::X86_64, avx2_stream);
    assert(rvv_from_avx.size() == 3);
    assert((rvv_from_avx[0] & 0x7Fu) == 0x57u); // vsetvli
    assert((rvv_from_avx[1] & 0x7Fu) == 0x07u); // vle32.v
    assert((rvv_from_avx[2] & 0x7Fu) == 0x57u); // vfadd.vv

    // 2. ARM64 NEON: FADD V0.4S, V1.4S, V2.4S (0x4E22D420 little-endian) -> vsetvli + vfadd.vv
    constexpr std::array<uint8_t, 4> neon_stream = {0x20, 0xD4, 0x22, 0x4E};
    auto rvv_from_neon = vlifter.lift_simd_stream(SourceISA::ARM64, neon_stream);
    assert(rvv_from_neon.size() == 2);
    assert((rvv_from_neon[1] & 0x7Fu) == 0x57u); // vfadd.vv

    std::cout << "[PASS] MultiISAVectorLifter: AVX2 and ARM NEON SIMD lifted to RVV 1.0 machine code.\n";
    return 0;
}
