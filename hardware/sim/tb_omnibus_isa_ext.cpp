#include <cassert>
#include <cstdint>
#include <iostream>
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
