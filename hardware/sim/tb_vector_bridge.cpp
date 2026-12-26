#include <cassert>
#include <cstdint>
#include <iostream>
#include <verilated.h>
#include "Vomnibus_vector_bridge.h"

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    auto* dut = new Vomnibus_vector_bridge;
    dut->clk = 0; dut->rst_n = 1; dut->vreg_we = 1;

    dut->guest_isa_mode = 1; dut->guest_vreg_idx = 17; dut->eval();
    assert(dut->rvv_vreg_addr == 1 && dut->rvv_byte_mask == 0xFFFFFFFFFFFFFFFFULL);

    dut->guest_isa_mode = 2; dut->guest_vreg_idx = 25; dut->eval();
    assert(dut->rvv_vreg_addr == 25 && dut->rvv_byte_mask == 0x000000000000FFFFULL);

    std::cout << "[PASS] omnibus_vector_bridge verified.\n";
    delete dut;
    return 0;
}
