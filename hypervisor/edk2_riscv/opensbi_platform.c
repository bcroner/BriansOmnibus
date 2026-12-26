#include "opensbi_platform.h"

static inline void omnibus_write_csr_7c0(uint64_t val) {
#if defined(__riscv)
    __asm__ volatile("csrw 0x7c0, %0" :: "r"(val) : "memory");
#else
    (void)val;
#endif
}

void omnibus_opensbi_early_init(omnibus_opensbi_boot_state_t* state, uint32_t hart_id) {
    if (!state) return;

    state->hart_id = hart_id;
    // Hart 1 (Windows 11 x86_64/ARM64) starts with TSO enabled (1); Harts 0, 2, 3 start in RVWMO (0)
    state->csr_mem_mode = (hart_id == 1U) ? 1ULL : 0ULL;
    omnibus_write_csr_7c0(state->csr_mem_mode);

    // Delegate H-extension & virtual-supervisor traps directly to HS-mode Linux KVM
    state->medeleg    = OMNIBUS_MEDELEG_HYPERVISOR_MASK;
    state->mideleg    = OMNIBUS_MIDELEG_HYPERVISOR_MASK;
    state->mcounteren = 0xFFFFFFFFULL;

    // Bind platform MMIO apertures matching omnibus_soc.sv and omnibus_board.dts
    state->mmio_smc_base    = 0x30000000ULL;
    state->mmio_virtio_base = 0x30001000ULL;
}
