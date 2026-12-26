#include <cassert>
#include <cstdint>
#include <iostream>
#include <verilated.h>
#include "Vomnibus_decoder.h"

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    auto* dut = new Vomnibus_decoder;

    // 1. Standard RV64 SUB x10, x11, x12 (funct7=0x20, rs2=12, rs1=11, funct3=0, rd=10, opc=0x33)
    dut->inst = (0x20u << 25) | (12u << 20) | (11u << 15) | (0u << 12) | (10u << 7) | 0x33u;
    dut->eval();
    assert(dut->alu_sub_mode == 1 && dut->flag_update_en == 0 && dut->is_omnibus_custom == 0);

    // 2. CSRRW x0, 0x7C0, x5 (Enable TSO memory mode)
    dut->inst = (0x7C0u << 20) | (5u << 15) | (1u << 12) | (0u << 7) | 0x73u;
    dut->eval();
    assert(dut->csr_we == 1 && dut->csr_addr == 0x7C0 && dut->rs1 == 5);

    // 3. Custom-0 X-Omnibus Flagged SUB (opc=0x0B, funct3=0x1 -> sub_mode=1, flag_update_en=1)
    dut->inst = (12u << 20) | (11u << 15) | (1u << 12) | (10u << 7) | 0x0Bu;
    dut->eval();
    assert(dut->is_omnibus_custom == 1 && dut->flag_update_en == 1 && dut->alu_sub_mode == 1);

    std::cout << "[PASS] omnibus_decoder: RV64, CSR 0x7C0, and X-Omnibus Custom-0 decoding verified.\n";
    delete dut;
    return 0;
}
