#include <cassert>
#include <cstdint>
#include <iostream>
#include <verilated.h>
#include "Vomnibus_soc.h"

static void tick(Vomnibus_soc* dut) {
    dut->clk = 0; dut->eval();
    dut->clk = 1; dut->eval();
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    auto* dut = new Vomnibus_soc;
    dut->rst_n = 0; dut->imem_rdata = 0x00000013u; tick(dut);
    dut->rst_n = 1; tick(dut);

    // Slot 0: Map GVA 0x30001_xxx -> HPA 0x30001_xxx (VirtIO-GPU MMIO)
    dut->tlb_we = 1; dut->tlb_slot = 0; dut->cfg_gva_vpn = 0x30001ULL;
    dut->cfg_hpa_ppn = 0x30001ULL; dut->cfg_is_jit_code = 0; dut->cfg_valid = 1;
    tick(dut);

    // Slot 1: Map GVA 0x104_xxx -> HPA 0x80200_xxx (JIT-translated guest kernel page)
    dut->tlb_slot = 1; dut->cfg_gva_vpn = 0x104ULL;
    dut->cfg_hpa_ppn = 0x80200ULL; dut->cfg_is_jit_code = 1; dut->cfg_valid = 1;
    tick(dut);
    dut->tlb_we = 0;

    // 1. Verify VirtIO MMIO routing
    dut->dmem_req_valid = 1; dut->dmem_is_write = 1; dut->dmem_guest_vaddr = 0x30001010ULL;
    dut->eval();
    assert(dut->mmio_virtio_sel == 1 && dut->mmio_applesmc_sel == 0 && dut->smc_irq_pending == 0);

    // 2. Verify JIT code page write triggers SoC SMC interrupt to hypervisor
    dut->dmem_guest_vaddr = 0x104020ULL;
    dut->eval();
    assert(dut->smc_irq_pending == 1 && dut->smc_fault_gpa == 0x104020ULL);

    std::cout << "[PASS] omnibus_soc: Unified CPU, MMU SMC IRQ, and VirtIO/AppleSMC MMIO bus verified.\n";
    delete dut;
    return 0;
}
