#include <cassert>
#include <cstdint>
#include <iostream>
#include <verilated.h>
#include "Vomnibus_mmu.h"

static void tick(Vomnibus_mmu* dut) {
    dut->clk = 0; dut->eval();
    dut->clk = 1; dut->eval();
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    auto* dut = new Vomnibus_mmu;
    dut->rst_n = 0; tick(dut);
    dut->rst_n = 1; tick(dut);

    // Map GVA page 0x0000_0000_0010_4 -> HPA page 0x0000_0000_8020_0 with JIT code watch enabled
    dut->tlb_we          = 1;
    dut->tlb_slot        = 0;
    dut->cfg_gva_vpn     = 0x104ULL;
    dut->cfg_hpa_ppn     = 0x80200ULL;
    dut->cfg_is_jit_code = 1;
    dut->cfg_valid       = 1;
    tick(dut);
    dut->tlb_we = 0;

    // 1. Read from JIT code page -> hits TLB cleanly without SMC trap
    dut->mem_req_valid = 1;
    dut->mem_is_write  = 0;
    dut->guest_vaddr   = 0x104020ULL;
    dut->eval();
    assert(dut->tlb_hit == 1 && dut->host_paddr == 0x80200020ULL && dut->smc_trap_valid == 0);

    // 2. Write to JIT code page (self-modifying kernel patch) -> fires SMC trap!
    dut->mem_is_write = 1;
    dut->eval();
    assert(dut->smc_trap_valid == 1 && dut->smc_trap_gpa == 0x104020ULL);

    std::cout << "[PASS] omnibus_mmu: Two-stage TLB translation and hardware SMC write-trap verified.\n";
    delete dut;
    return 0;
}
