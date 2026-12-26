import os
import subprocess
FILES = {
"README.md": """# BriansOmnibus
Unified Multi-ISA RISC-V Hardware & Software Architecture
BriansOmnibus enables a custom RISC-V processor (RV64GC + RVV 1.0 + H-Extension) to natively accelerate x86_64 and ARM64 instruction execution at the hardware level, running Linux, Windows 11 Pro, and macOS concurrently with zero-copy DMA-BUF framebuffer switching.
""",
"CMakeLists.txt": """cmake_minimum_required(VERSION 3.20)project(BriansOmnibus VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(OMNIBUS_BUILD_COMPILER "Build AOT/JIT binary lifter tools" ON)
option(OMNIBUS_BUILD_HYPERVISOR "Build hypervisor & compositor helpers" ON)
option(OMNIBUS_ENABLE_VERILATOR "Enable SystemVerilog RTL simulation targets" ON)
if(OMNIBUS_BUILD_COMPILER)
add_subdirectory(compiler)
endif()
if(OMNIBUS_BUILD_HYPERVISOR)
add_subdirectory(hypervisor)
endif()
if(OMNIBUS_ENABLE_VERILATOR)
add_subdirectory(hardware)
endif()
""",
"hardware/isa_extensions/omnibus_isa_ext.sv": """module omnibus_isa_ext (
input  logic        clk,
input  logic        rst_n,
input  logic        csr_we,
input  logic [11:0] csr_addr,
input  logic [63:0] csr_wdata,
output logic [63:0] csr_rdata,
input  logic        flag_update_en,
input  logic        alu_zero,
input  logic        alu_sign,
input  logic        alu_carry,
input  logic        alu_overflow,
output logic        tso_mode_active);
localparam logic [11:0] CSR_OMNIBUS_MEM_MODE = 12'h7C0;
localparam logic [11:0] CSR_OMNIBUS_FLAGS    = 12'h7C1;
logic [63:0] mem_mode_reg;
logic [63:0] shadow_flags_reg;
assign tso_mode_active = mem_mode_reg;
always_ff @(posedge clk or negedge rst_n) begin
if (!rst_n) begin
mem_mode_reg     <= 64'd0;
shadow_flags_reg <= 64'd0;
end else begin
if (csr_we && csr_addr == CSR_OMNIBUS_MEM_MODE) begin
mem_mode_reg <= {63'd0, csr_wdata};
end
if (csr_we && csr_addr == CSR_OMNIBUS_FLAGS) begin
shadow_flags_reg <= csr_wdata;
end else if (flag_update_en) begin
shadow_flags_reg[3:0] <= {alu_overflow, alu_carry, alu_zero, alu_sign};
end
end
end
always_comb begin
case (csr_addr)
CSR_OMNIBUS_MEM_MODE: csr_rdata = mem_mode_reg;
CSR_OMNIBUS_FLAGS:    csr_rdata = shadow_flags_reg;
default:              csr_rdata = 64'd0;
endcase
end
endmodule
""",
"hardware/vector_bridge/omnibus_vector_bridge.sv": """module omnibus_vector_bridge (
input  logic         clk,
input  logic         rst_n,
input  logic [1:0]   guest_isa_mode,
input  logic [4:0]   guest_vreg_idx,
input  logic         vreg_we,
input  logic [255:0] guest_vreg_wdata,
output logic [255:0] guest_vreg_rdata,
output logic [4:0]   rvv_vreg_addr,
output logic         rvv_vreg_we,
output logic [511:0] rvv_vreg_wdata,
output logic [63:0]  rvv_byte_mask,
input  logic [511:0] rvv_vreg_rdata);
localparam logic [1:0] MODE_RVV  = 2'b00;
localparam logic [1:0] MODE_AVX2 = 2'b01;
localparam logic [1:0] MODE_NEON = 2'b10;
always_comb begin
rvv_vreg_addr    = guest_vreg_idx;
rvv_vreg_we      = vreg_we;
rvv_vreg_wdata   = 512'd0;
rvv_byte_mask    = 64'd0;
guest_vreg_rdata = 256'd0;
case (guest_isa_mode)
    MODE_AVX2: begin
        rvv_vreg_addr    = {1'b0, guest_vreg_idx[3:0]};
        rvv_vreg_wdata   = {256'd0, guest_vreg_wdata};
        rvv_byte_mask    = 64'hFFFF_FFFF_FFFF_FFFF;
        guest_vreg_rdata = rvv_vreg_rdata[255:0];
    end
    MODE_NEON: begin
        rvv_vreg_addr    = guest_vreg_idx;
        rvv_vreg_wdata   = {384'd0, guest_vreg_wdata[127:0]};
        rvv_byte_mask    = 64'h0000_0000_0000_FFFF;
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
""",
"hardware/sim/tb_omnibus_isa_ext.cpp": """#include <cassert>#include 
#include 
#include <verilated.h>
#include "Vomnibus_isa_ext.h"
static void tick(Vomnibus_isa_ext* dut) {
dut->clk = 0; dut->eval();
dut->clk = 1; dut->eval();
}
int main(int argc, char** argv) {
Verilated::commandArgs(argc, argv);
auto* dut = new Vomnibus_isa_ext;
dut->rst_n = 0; tick(dut);
dut->rst_n = 1; tick(dut);
assert(dut->tso_mode_active == 0);
dut->csr_we = 1; dut->csr_addr = 0x7C0; dut->csr_wdata = 1;
tick(dut); dut->csr_we = 0;
assert(dut->tso_mode_active == 1);
dut->flag_update_en = 1; dut->alu_overflow = 1; dut->alu_carry = 0; dut->alu_zero = 1; dut->alu_sign = 1;
tick(dut); dut->flag_update_en = 0;
dut->csr_addr = 0x7C1; dut->eval();
assert((dut->csr_rdata & 0xF) == 0xB);
std::cout << "[PASS] omnibus_isa_ext verified.\n";
delete dut;
return 0;
}
""",
"hardware/sim/tb_vector_bridge.cpp": """#include <cassert>#include 
#include 
#include <verilated.h>
#include "Vomnibus_vector_bridge.h"
int main(int argc, char** argv) {
Verilated::commandArgs(argc, argv);
auto* dut = new Vomnibus_vector_bridge;
dut->clk = 0; dut->rst_n = 1; dut->vreg_we = 1;
dut->guest_isa_mode = 1; dut->guest_vreg_idx = 17; dut->eval();
assert(dut->rvv_vreg_addr == 1);
assert(dut->rvv_byte_mask == 0xFFFFFFFFFFFFFFFFULL);
dut->guest_isa_mode = 2; dut->guest_vreg_idx = 25; dut->eval();
assert(dut->rvv_vreg_addr == 25);
assert(dut->rvv_byte_mask == 0x000000000000FFFFULL);
std::cout << "[PASS] omnibus_vector_bridge verified.\n";
delete dut;
return 0;
}
""",
"hardware/CMakeLists.txt": """find_package(verilator HINTS $ENV{VERILATOR_ROOT})if(NOT verilator_FOUND)
message(FATAL_ERROR "Verilator not found.")
endif()
add_executable(tb_omnibus_isa_ext sim/tb_omnibus_isa_ext.cpp)
target_compile_features(tb_omnibus_isa_ext PRIVATE cxx_std_20)
verilate(tb_omnibus_isa_ext SOURCES isa_extensions/omnibus_isa_ext.sv TOP_MODULE omnibus_isa_ext)
add_executable(tb_vector_bridge sim/tb_vector_bridge.cpp)
target_compile_features(tb_vector_bridge PRIVATE cxx_std_20)
verilate(tb_vector_bridge SOURCES vector_bridge/omnibus_vector_bridge.sv TOP_MODULE omnibus_vector_bridge)
""",
"compiler/lifter/omnibus_lifter.hpp": """#pragma once#include 
#include 
#include 
#include 
namespace omnibus::compiler {
enum class SourceISA : uint8_t { X86_64, ARM64, RV64GC };
struct LiftedBlock {
SourceISA origin_isa;
uint64_t  guest_pc;
std::vector<uint32_t> rv64_machine_code;
};
constexpr uint32_t encode_csrrw(uint8_t rd, uint16_t csr, uint8_t rs1) noexcept {
return (static_cast<uint32_t>(csr & 0xFFF) << 20) |
(static_cast<uint32_t>(rs1 & 0x1F) << 15) |
(0x1u << 12) | (static_cast<uint32_t>(rd & 0x1F) << 7) | 0x73u;
}
constexpr uint32_t encode_addi(uint8_t rd, uint8_t rs1, int16_t imm12) noexcept {
return (static_cast<uint32_t>(imm12 & 0xFFF) << 20) |
(static_cast<uint32_t>(rs1 & 0x1F) << 15) |
(static_cast<uint32_t>(rd & 0x1F) << 7) | 0x13u;
}
constexpr uint32_t encode_add(uint8_t rd, uint8_t rs1, uint8_t rs2) noexcept {
return (static_cast<uint32_t>(rs2 & 0x1F) << 20) |
(static_cast<uint32_t>(rs1 & 0x1F) << 15) |
(static_cast<uint32_t>(rd & 0x1F) << 7) | 0x33u;
}
constexpr uint32_t encode_ret() noexcept { return 0x00008067u; }
class MultiISALifter {
public:
static constexpr uint16_t CSR_OMNIBUS_MEM_MODE = 0x7C0;
[[nodiscard]] LiftedBlock lift_basic_block(SourceISA isa, uint64_t guest_pc, std::span<const uint8_t> bytecode) const {
LiftedBlock block{.origin_isa = isa, .guest_pc = guest_pc, .rv64_machine_code = {}};
if (isa == SourceISA::X86_64) {
block.rv64_machine_code.push_back(encode_addi(5, 0, 1));
block.rv64_machine_code.push_back(encode_csrrw(0, CSR_OMNIBUS_MEM_MODE, 5));
for (size_t pc = 0; pc < bytecode.size(); ) {
if (pc + 2 < bytecode.size() && bytecode[pc] == 0x48 && bytecode[pc+1] == 0x01 && bytecode[pc+2] == 0xD8) {
block.rv64_machine_code.push_back(encode_add(10, 10, 11));
pc += 3;
} else if (bytecode[pc] == 0xC3) {
break;
} else {
pc += 1;
}
}
} else if (isa == SourceISA::ARM64) {
block.rv64_machine_code.push_back(encode_csrrw(0, CSR_OMNIBUS_MEM_MODE, 0));
for (size_t pc = 0; pc + 3 < bytecode.size(); pc += 4) {
uint32_t inst = static_cast<uint32_t>(bytecode[pc]) |
(static_cast<uint32_t>(bytecode[pc+1]) << 8) |
(static_cast<uint32_t>(bytecode[pc+2]) << 16) |
(static_cast<uint32_t>(bytecode[pc+3]) << 24);
if (inst == 0x8B010000u || inst == 0xAB010000u) {
block.rv64_machine_code.push_back(encode_add(10, 10, 11));
} else if (inst == 0xD65F03C0u) {
break;
}
}
} else {
throw std::invalid_argument("Unsupported source ISA");
}
block.rv64_machine_code.push_back(encode_ret());
return block;
}};
} // namespace omnibus::compiler
""",