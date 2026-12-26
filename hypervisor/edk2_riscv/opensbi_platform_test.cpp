#include "opensbi_platform.h"
#include <cassert>
#include <iostream>

int main() {
    omnibus_opensbi_boot_state_t hart0{};
    omnibus_opensbi_boot_state_t hart1{};

    omnibus_opensbi_early_init(&hart0, 0);
    omnibus_opensbi_early_init(&hart1, 1);

    assert(hart0.csr_mem_mode == 0ULL && "Hart 0 (Linux RV64) must boot in RVWMO");
    assert(hart1.csr_mem_mode == 1ULL && "Hart 1 (Windows 11) must boot with TSO enabled");
    assert((hart0.medeleg & (1ULL << 20)) != 0 && "Guest page fault delegation missing");
    assert((hart0.mideleg & (1ULL << 10)) != 0 && "VS external IRQ delegation missing");
    assert(hart0.mmio_smc_base == 0x30000000ULL && hart0.mmio_virtio_base == 0x30001000ULL);

    std::cout << "[PASS] opensbi_platform: M-mode CSR 0x7C0 init & H-extension trap delegation verified.\n";
    return 0;
}
