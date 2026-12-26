#include <cassert>
#include <cstdint>
#include <iostream>
#include <verilated.h>
#include "Vomnibus_quad_cluster.h"

static void tick(Vomnibus_quad_cluster* dut) {
    dut->clk = 0; dut->eval();
    dut->clk = 1; dut->eval();
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    auto* dut = new Vomnibus_quad_cluster;

    for (int i = 0; i < 4; ++i) {
        dut->core_guest_isa[i]  = (i == 1) ? 1 : ((i == 2) ? 2 : 0);
        dut->core_imem_rdata[i] = 0x00000013u; // NOP
    }
    dut->rst_n = 0; tick(dut);
    dut->rst_n = 1; tick(dut);

    // Map JIT code page 0x104 -> 0x80200 in cluster MMU
    dut->tlb_we = 1; dut->tlb_slot = 0; dut->cfg_gva_vpn = 0x104ULL;
    dut->cfg_hpa_ppn = 0x80200ULL; dut->cfg_is_jit_code = 1; dut->cfg_valid = 1;
    tick(dut);
    dut->tlb_we = 0;

    // Issue parallel ADD x3, x1(25), x2(17) -> 42 across all 4 cores simultaneously
    uint32_t add_inst = (2u << 20) | (1u << 15) | (3u << 7) | 0x33u;
    for (int i = 0; i < 4; ++i) dut->core_imem_rdata[i] = add_inst;
    tick(dut);

    for (int i = 0; i < 4; ++i) dut->core_imem_rdata[i] = 0x00000013u;
    tick(dut);
    tick(dut);
    assert(dut->core_wb_we == 0xF);
    for (int i = 0; i < 4; ++i) {
        assert(dut->core_wb_addr[i] == 3 && dut->core_wb_data[i] == 42);
    }

    // Core 1 (Windows 11) writes to JIT code page -> fires SMC IRQ & snoops Cores 0, 2, 3 (mask 0b1101 = 0xD)
    dut->bus_master_id = 1; dut->dmem_req_valid = 1; dut->dmem_is_write = 1; dut->dmem_guest_vaddr = 0x104020ULL;
    dut->eval();
    assert(dut->cluster_smc_irq == 1 && dut->snoop_invalidate_mask == 0xD);

    std::cout << "[PASS] omnibus_quad_cluster: 4-core SMP retirement, MOESI snoop mask, and SMC IRQ verified.\n";
    delete dut;
    return 0;
}
