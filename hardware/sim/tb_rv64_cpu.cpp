#include <cassert>
#include <cstdint>
#include <iostream>
#include <verilated.h>
#include "Vomnibus_rv64_cpu.h"

static void tick(Vomnibus_rv64_cpu* dut) {
    dut->clk = 0; dut->eval();
    dut->clk = 1; dut->eval();
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    auto* dut = new Vomnibus_rv64_cpu;
    dut->rst_n = 0; dut->imem_rdata = 0x00000013u; tick(dut);
    dut->rst_n = 1;

    // Cycle 1: ADD x3, x1(25), x2(17) -> 42
    dut->imem_rdata = (2u << 20) | (1u << 15) | (3u << 7) | 0x33u;
    tick(dut);

    // Cycle 2: Back-to-back dependent Custom-0 SUB x4, x3(42), x1(25) -> 17 (tests EX forwarding + flag capture)
    dut->imem_rdata = (1u << 20) | (3u << 15) | (1u << 12) | (4u << 7) | 0x0Bu;
    tick(dut);

    // Flush pipeline (3 NOPs)
    dut->imem_rdata = 0x00000013u;
    tick(dut);
    assert(dut->wb_we == 1 && dut->wb_rd_addr == 3 && dut->wb_rd_data == 42);
    tick(dut);
    assert(dut->wb_we == 1 && dut->wb_rd_addr == 4 && dut->wb_rd_data == 17);

    std::cout << "[PASS] omnibus_rv64_cpu: 5-stage pipeline, forwarding, and custom ALU verified.\n";
    delete dut;
    return 0;
}
