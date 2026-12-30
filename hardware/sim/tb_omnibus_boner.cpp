#include "Vomnibus_soc.h"
#include "verilated.h"
#include <cassert>
#include <iostream>

static void tick(Vomnibus_soc* dut) {
    dut->clk = 0; dut->eval();
    dut->clk = 1; dut->eval();
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    Vomnibus_soc dut;
    dut.clk = 0; dut.rst_n = 0; dut.active_guest_isa = 0; dut.imem_rdata = 0x00000013;
    dut.tlb_we = 0; dut.dmem_req_valid = 0; dut.dmem_is_write = 0; dut.dmem_guest_vaddr = 0; dut.dmem_wdata = 0;
    tick(&dut); dut.rst_n = 1; tick(&dut);

    dut.tlb_we = 1; dut.tlb_slot = 0; dut.cfg_gva_vpn = 0x30002; dut.cfg_hpa_ppn = 0x30002;
    dut.cfg_is_jit_code = 0; dut.cfg_valid = 1;
    tick(&dut); dut.tlb_we = 0;

    dut.dmem_req_valid = 1; dut.dmem_is_write = 1;
    dut.dmem_guest_vaddr = 0x30002000ULL; dut.dmem_wdata = 0x301ULL;
    tick(&dut);
    assert(dut.mmio_boner_sel == 1);

    dut.dmem_is_write = 0;
    tick(&dut);
    dut.dmem_req_valid = 0;
    assert(dut.boner_mmio_rdata == 0x301U);

    std::cout << "[PASS] BriansOmnibus SoC + BriansBonerCores MMIO (0x3000_2000) | CTRL Readback=0x"
              << std::hex << dut.boner_mmio_rdata << std::dec << "\n";
    return 0;
}
