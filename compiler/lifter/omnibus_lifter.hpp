#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace omnibus::compiler {

enum class SourceISA : uint8_t { X86_64, ARM64 };

struct LiftedBlock {
    SourceISA origin_isa;
    uint64_t guest_pc;
    std::vector<uint32_t> rv64_code;
};

constexpr uint32_t rv_csrrw(uint8_t rd, uint16_t csr, uint8_t rs1) noexcept {
    return (uint32_t(csr & 0xFFF) << 20) | (uint32_t(rs1 & 0x1F) << 15) | (1u << 12) | (uint32_t(rd & 0x1F) << 7) | 0x73u;
}
constexpr uint32_t rv_addi(uint8_t rd, uint8_t rs1, int16_t imm) noexcept {
    return (uint32_t(imm & 0xFFF) << 20) | (uint32_t(rs1 & 0x1F) << 15) | (uint32_t(rd & 0x1F) << 7) | 0x13u;
}
constexpr uint32_t rv_add(uint8_t rd, uint8_t rs1, uint8_t rs2) noexcept {
    return (uint32_t(rs2 & 0x1F) << 20) | (uint32_t(rs1 & 0x1F) << 15) | (uint32_t(rd & 0x1F) << 7) | 0x33u;
}

class MultiISALifter {
public:
    [[nodiscard]] LiftedBlock lift(SourceISA isa, uint64_t pc, std::span<const uint8_t> code) const {
        LiftedBlock out{isa, pc, {}};
        if (isa == SourceISA::X86_64) {
            out.rv64_code.push_back(rv_addi(5, 0, 1));
            out.rv64_code.push_back(rv_csrrw(0, 0x7C0, 5));
            for (size_t i = 0; i + 2 < code.size(); ++i) {
                if (code[i] == 0x48 && code[i+1] == 0x01 && code[i+2] == 0xD8) {
                    out.rv64_code.push_back(rv_add(10, 10, 11));
                    i += 2;
                }
            }
        } else {
            out.rv64_code.push_back(rv_csrrw(0, 0x7C0, 0));
            for (size_t i = 0; i + 3 < code.size(); i += 4) {
                uint32_t w = code[i] | (code[i+1] << 8) | (code[i+2] << 16) | (code[i+3] << 24);
                if (w == 0x8B010000u || w == 0xAB010000u) out.rv64_code.push_back(rv_add(10, 10, 11));
            }
        }
        out.rv64_code.push_back(0x00008067u);
        return out;
    }
};
} // namespace omnibus::compiler
