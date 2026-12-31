#include "opensbi_platform.h"
#include "check.hpp"
#include <iostream>

int main() {
    omnibus_opensbi_boot_state_t hart0{};
    omnibus_opensbi_boot_state_t hart1{};

    omnibus_opensbi_early_init(&hart0, 0);
    omnibus_opensbi_early_init(&hart1, 1);

    CHECK(hart0.csr_mem_mode == 0ULL);
    CHECK(hart1.csr_mem_mode == 1ULL);
    CHECK((hart0.medeleg & (1ULL << 20)) != 0);
    CHECK((hart0.mideleg & (1ULL << 10)) != 0);
    CHECK(hart0.mmio_smc_base == 0x30000000ULL && hart0.mmio_virtio_base == 0x30001000ULL);

    std::cout << "[PASS] opensbi_platform: M-mode CSR 0x7C0 init & H-extension trap delegation verified.\n";
    return 0;
}
