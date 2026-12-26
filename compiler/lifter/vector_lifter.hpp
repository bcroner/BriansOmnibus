#pragma once
#include "omnibus_lifter.hpp"
#include <cstdint>
#include <span>
#include <vector>

namespace omnibus::compiler {

// Encodes RISC-V Vector vsetvli rd, rs1, vtypei (opcode 0x57, funct3 = 7)
constexpr uint32_t encode_vsetvli(uint8_t rd, uint8_t rs1, uint16_t vtypei) noexcept {
    return (static_cast<uint32_t>(vtypei & 0x7FF) << 20) |
           (static_cast<uint32_t>(rs1 & 0x1F) << 15) |
           (0x7u << 12) |
           (static_cast<uint32_t>(rd & 0x1F) << 7) |
           0x57u;
}

// Encodes RISC-V Vector vfadd.vv vd, vs2, vs1, vm=1 (funct6=0x00, funct3=0x1 OPFVV, opcode 0x57)
constexpr uint32_t encode_vfadd_vv(uint8_t vd, uint8_t vs2, uint8_t vs1, bool unmasked = true) noexcept {
    return (0x00u << 26) |
           ((unmasked ? 1u : 0u) << 25) |
           (static_cast<uint32_t>(vs2 & 0x1F) << 20) |
           (static_cast<uint32_t>(vs1 & 0x1F) << 15) |
           (0x1u << 12) |
           (static_cast<uint32_t>(vd & 0x1F) << 7) |
           0x57u;
}

// Encodes RISC-V Vector Unit-Stride Load vle32.v vd, (rs1), vm=1 (width=0x6, opcode 0x07)
constexpr uint32_t encode_vle32_v(uint8_t vd, uint8_t rs1, bool unmasked = true) noexcept {
    return (0x00u << 26) |
           ((unmasked ? 1u : 0u) << 25) |
           (0x00u << 20) |
           (static_cast<uint32_t>(rs1 & 0x1F) << 15) |
           (0x6u << 12) |
           (static_cast<uint32_t>(vd & 0x1F) << 7) |
           0x07u;
}

class MultiISAVectorLifter {
public:
    // vtypei: SEW=32-bit float (0b010 << 3 = 0x10), LMUL=1 (0x0) -> 0x010
    static constexpr uint16_t VTYPE_F32_M1 = 0x010;

    [[nodiscard]] std::vector<uint32_t> lift_simd_stream(SourceISA isa, std::span<const uint8_t> bytes) const {
        std::vector<uint32_t> rvv_out;
        rvv_out.reserve((bytes.size() / 4) + 4);

        if (isa == SourceISA::X86_64) {
            // Configure RVV vector length for 8 x FP32 (256-bit AVX2 YMM width)
            rvv_out.push_back(encode_vsetvli(0, 0, VTYPE_F32_M1));
            for (size_t i = 0; i + 3 < bytes.size(); ) {
                // 3-byte VEX prefix 0xC4 0xE1 0x74 + opcode 0x58 (VADDPS ymm0, ymm1, ymm2)
                if (bytes[i] == 0xC4 && bytes[i + 1] == 0xE1 && bytes[i + 2] == 0x74 && bytes[i + 3] == 0x58) {
                    rvv_out.push_back(encode_vfadd_vv(0, 1, 2));
                    i += 4;
                } else if (bytes[i] == 0xC5 && bytes[i + 1] == 0xFC && bytes[i + 2] == 0x28) {
                    // 2-byte VEX VMOVAPS ymm0, [a0]
                    rvv_out.push_back(encode_vle32_v(0, 10));
                    i += 3;
                } else {
                    i += 1;
                }
            }
        } else if (isa == SourceISA::ARM64) {
            // Configure RVV vector length for 4 x FP32 (128-bit ARM NEON Q-register width)
            rvv_out.push_back(encode_vsetvli(0, 0, VTYPE_F32_M1));
            for (size_t i = 0; i + 3 < bytes.size(); i += 4) {
                uint32_t inst = static_cast<uint32_t>(bytes[i]) |
                               (static_cast<uint32_t>(bytes[i + 1]) << 8) |
                               (static_cast<uint32_t>(bytes[i + 2]) << 16) |
                               (static_cast<uint32_t>(bytes[i + 3]) << 24);
                // ARM64 NEON FADD V0.4S, V1.4S, V2.4S (0x4E22D420)
                if (inst == 0x4E22D420u) {
                    rvv_out.push_back(encode_vfadd_vv(0, 1, 2));
                }
            }
        }
        return rvv_out;
    }
};

} // namespace omnibus::compiler
