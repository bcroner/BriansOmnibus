#!/usr/bin/env bash
set -euo pipefail
mkdir -p compiler/lifter 
compiler/jit_cache 
hardware/vector_bridge 
hardware/sim 
hypervisor/compositor

==============================================================================


STAGE 1: C++20 AOT/JIT Multi-ISA Binary Lifter (x86_64 & ARM64 -> RV64GC + CSR)


==============================================================================

cat << 'EOF' > compiler/lifter/omnibus_lifter.hpp
#pragma once
#include 
#include 
#include 
#include <string_view>
#include 
namespace omnibus::compiler {
enum class SourceISA : uint8_t {
X86_64,
ARM64,
RV64GC
};
struct LiftedBlock {
SourceISA origin_isa;
uint64_t  guest_pc;
std::vector<uint32_t> rv64_machine_code;
};
// Encodes RISC-V CSRRW instruction: rd = CSR[csr]; CSR[csr] = rs1
constexpr uint32_t encode_csrrw(uint8_t rd, uint16_t csr, uint8_t rs1) noexcept {
return (static_cast<uint32_t>(csr & 0xFFF) << 20) |
(static_cast<uint32_t>(rs1 & 0x1F) << 15) |
(0x1u << 12) |
(static_cast<uint32_t>(rd & 0x1F) << 7) |
0x73u;
}
// Encodes RISC-V ADDI instruction: rd = rs1 + imm12
constexpr uint32_t encode_addi(uint8_t rd, uint8_t rs1, int16_t imm12) noexcept {
return (static_cast<uint32_t>(imm12 & 0xFFF) << 20) |
(static_cast<uint32_t>(rs1 & 0x1F) << 15) |
(0x0u << 12) |
(static_cast<uint32_t>(rd & 0x1F) << 7) |
0x13u;
}
// Encodes RISC-V ADD instruction: rd = rs1 + rs2
constexpr uint32_t encode_add(uint8_t rd, uint8_t rs1, uint8_t rs2) noexcept {
return (0x00u << 25) |
(static_cast<uint32_t>(rs2 & 0x1F) << 20) |
(static_cast<uint32_t>(rs1 & 0x1F) << 15) |
(0x0u << 12) |
(static_cast<uint32_t>(rd & 0x1F) << 7) |
0x33u;
}
// Encodes RISC-V RET (JALR x0, x1, 0)
constexpr uint32_t encode_ret() noexcept {
return (0x0u << 20) | (0x1u << 15) | (0x0u << 12) | (0x0u << 7) | 0x67u;
}
class MultiISALifter {
public:
static constexpr uint16_t CSR_OMNIBUS_MEM_MODE = 0x7C0;
static constexpr uint16_t CSR_OMNIBUS_FLAGS    = 0x7C1;
[[nodiscard]] LiftedBlock lift_basic_block(
SourceISA isa,
uint64_t guest_pc,
std::span<const uint8_t> bytecode) const
{
LiftedBlock block{.origin_isa = isa, .guest_pc = guest_pc, .rv64_machine_code = {}};
block.rv64_machine_code.reserve((bytecode.size() / 2) + 8);
// Emit hardware memory-ordering prologue:
// x86_64 requires TSO (CSR 0x7C0 = 1); ARM64 uses weak ordering (CSR 0x7C0 = 0)
if (isa == SourceISA::X86_64) {
    block.rv64_machine_code.push_back(encode_addi(5, 0, 1)); // li t0, 1
    block.rv64_machine_code.push_back(encode_csrrw(0, CSR_OMNIBUS_MEM_MODE, 5));
} else {
    block.rv64_machine_code.push_back(encode_csrrw(0, CSR_OMNIBUS_MEM_MODE, 0));
}

if (isa == SourceISA::X86_64) {
    lift_x86_stream(bytecode, block.rv64_machine_code);
} else if (isa == SourceISA::ARM64) {
    lift_arm64_stream(bytecode, block.rv64_machine_code);
} else {
    throw std::invalid_argument("Unsupported source ISA for binary lifting");
}

block.rv64_machine_code.push_back(encode_ret());
return block;
}
private:
static void lift_x86_stream(std::span code, std::vector<uint32_t>& out) {
size_t pc = 0;
while (pc < code.size()) {
// REX.W (0x48) + ADD r/m64, r64 (0x01) + ModRM (0xD8: RAX += RBX)
if (pc + 2 < code.size() && code[pc] == 0x48 && code[pc + 1] == 0x01 && code[pc + 2] == 0xD8) {
// Map RAX -> x10 (a0), RBX -> x11 (a1); ALU auto-populates CSR 0x7C1 shadow EFLAGS
out.push_back(encode_add(10, 10, 11));
pc += 3;
} else if (code[pc] == 0x90) { // NOP
out.push_back(encode_addi(0, 0, 0));
pc += 1;
} else if (code[pc] == 0xC3) { // RET
break;
} else {
pc += 1; // Advance past unhandled byte in prototype decoder
}
}
}
static void lift_arm64_stream(std::span<const uint8_t> code, std::vector<uint32_t>& out) {
for (size_t pc = 0; pc + 3 < code.size(); pc += 4) {
uint32_t inst = static_cast<uint32_t>(code[pc]) |
(static_cast<uint32_t>(code[pc + 1]) << 8) |
(static_cast<uint32_t>(code[pc + 2]) << 16) |
(static_cast<uint32_t>(code[pc + 3]) << 24);
    // ARM64 ADD X0, X0, X1 (0x8B010000) or ADDS X0, X0, X1 (0xAB010000)
    if (inst == 0x8B010000u || inst == 0xAB010000u) {
        out.push_back(encode_add(10, 10, 11));
    } else if (inst == 0xD65F03C0u) { // RET
        break;
    }
}
}
};
} // namespace omnibus::compiler
EOF
cat << 'EOF' > compiler/lifter/lifter_test.cpp
#include "omnibus_lifter.hpp"
#include 
#include 
#include 
int main() {
using namespace omnibus::compiler;
MultiISALifter lifter;
// x86_64: add rax, rbx; ret
constexpr std::array<uint8_t, 4> x86_code = {0x48, 0x01, 0xD8, 0xC3};
auto x86_lifted = lifter.lift_basic_block(SourceISA::X86_64, 0x1000, x86_code);
assert(x86_lifted.rv64_machine_code.size() == 4);
// ARM64: adds x0, x0, x1; ret (little-endian)
constexpr std::array<uint8_t, 8> arm_code = {
0x00, 0x00, 0x01, 0xAB,
0xC0, 0x03, 0x5F, 0xD6
};
auto arm_lifted = lifter.lift_basic_block(SourceISA::ARM64, 0x2000, arm_code);
assert(arm_lifted.rv64_machine_code.size() == 3);
std::cout << "[PASS] MultiISALifter: x86_64 (TSO) and ARM64 (RVWMO) blocks lifted to RV64GC.\n";
return 0;
}
EOF
cat << 'EOF' > compiler/CMakeLists.txt
add_library(omnibus_lifter INTERFACE)
target_include_directories(omnibus_lifter INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/lifter)
add_executable(lifter_test lifter/lifter_test.cpp)
target_link_libraries(lifter_test PRIVATE omnibus_lifter)
target_compile_features(lifter_test PRIVATE cxx_std_20)
EOF

==============================================================================


STAGE 2: Vector Bridge RTL (AVX2 / ARM NEON -> RISC-V Vector RVV 1.0)


==============================================================================

cat << 'EOF' > hardware/vector_bridge/omnibus_vector_bridge.sv
// BriansOmnibus SIMD Vector Bridge
// Maps 256-bit AVX2 (YMM0-YMM15) and 128-bit ARM NEON (V0-V31) registers onto 512-bit RVV 1.0 VRF
module omnibus_vector_bridge (
input  logic         clk,
input  logic         rst_n,
// Guest ISA Mode: 2'b00 = Native RVV, 2'b01 = x86_64 AVX2, 2'b10 = ARM64 NEON
input  logic [1:0]   guest_isa_mode,
input  logic [4:0]   guest_vreg_idx,
input  logic         vreg_we,
input  logic [255:0] guest_vreg_wdata,
output logic [255:0] guest_vreg_rdata,
// Underlying 32 x 512-bit RVV 1.0 Physical Vector Register File Interface
output logic [4:0]   rvv_vreg_addr,
output logic         rvv_vreg_we,
output logic [511:0] rvv_vreg_wdata,
output logic [63:0]  rvv_byte_mask,
input  logic [511:0] rvv_vreg_rdata
);
localparam logic [1:0] MODE_RVV   = 2'b00;
localparam logic [1:0] MODE_AVX2  = 2'b01;
localparam logic [1:0] MODE_NEON  = 2'b10;
always_comb begin
rvv_vreg_addr  = guest_vreg_idx;
rvv_vreg_we    = vreg_we;
rvv_vreg_wdata = 512'd0;
rvv_byte_mask  = 64'd0;
guest_vreg_rdata = 256'd0;
case (guest_isa_mode)
    MODE_AVX2: begin
        // YMM0-YMM15 map directly to lower 256 bits of RVV v0-v15 (upper 256 zeroed per AVX spec)
        rvv_vreg_addr    = {1'b0, guest_vreg_idx[3:0]};
        rvv_vreg_wdata   = {256'd0, guest_vreg_wdata};
        rvv_byte_mask    = 64'hFFFF_FFFF_FFFF_FFFF; // Zero-extend upper YMM lane
        guest_vreg_rdata = rvv_vreg_rdata[255:0];
    end

    MODE_NEON: begin
        // ARM64 V0-V31 (128-bit Q-registers) map to lower 128 bits of RVV v0-v31
        rvv_vreg_addr    = guest_vreg_idx;
        rvv_vreg_wdata   = {384'd0, guest_vreg_wdata[127:0]};
        rvv_byte_mask    = 64'h0000_0000_0000_FFFF; // Preserve upper lanes or zero per policy
        guest_vreg_rdata = {128'd0, rvv_vreg_rdata[127:0]};
    end

    default: begin
        rvv_vreg_wdata   = {256'd0, guest_vreg_wdata};
        rvv_byte_mask    = 64'h0000_0000_FFFF_FFFF;
        guest_vreg_rdata = rvv_vreg_rdata[255:0];
    end
endcase
end
endmodule
EOF
cat << 'EOF' > hardware/sim/tb_vector_bridge.cpp
#include 
#include 
#include 
#include <verilated.h>
#include "Vomnibus_vector_bridge.h"
int main(int argc, char** argv) {
Verilated::commandArgs(argc, argv);
auto* dut = new Vomnibus_vector_bridge;
dut->clk = 0;
dut->rst_n = 1;
dut->vreg_we = 1;
// 1. Verify AVX2 (Mode 1) maps YMM17 -> v1 (4-bit alias) with 64-byte full mask
dut->guest_isa_mode = 1;
dut->guest_vreg_idx = 17;
dut->guest_vreg_wdata[0] = 0xDEADBEEF;
dut->eval();
assert(dut->rvv_vreg_addr == 1 && "AVX2 must alias YMM index to 4 bits (v0-v15)");
assert(dut->rvv_byte_mask == 0xFFFFFFFFFFFFFFFFULL && "AVX2 must zero-extend full 512b line");
// 2. Verify ARM NEON (Mode 2) maps V25 -> v25 with 16-byte (128-bit) lane mask
dut->guest_isa_mode = 2;
dut->guest_vreg_idx = 25;
dut->eval();
assert(dut->rvv_vreg_addr == 25 && "ARM NEON must map all 32 V-registers");
assert(dut->rvv_byte_mask == 0x000000000000FFFFULL && "ARM NEON must mask lower 128 bits");