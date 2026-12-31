#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CSR_OMNIBUS_MEM_MODE 0x7C0U
#define CSR_OMNIBUS_FLAGS    0x7C1U

// RISC-V M-mode -> HS-mode trap delegation bitmasks (Supervisor ecall, guest page faults, virtual-inst)
#define OMNIBUS_MEDELEG_HYPERVISOR_MASK \
    ((1ULL << 2)  | /* Illegal instruction */ \
     (1ULL << 8)  | /* Environment call from U/VU-mode */ \
     (1ULL << 10) | /* Environment call from VS-mode */ \
     (1ULL << 12) | /* Instruction page fault */ \
     (1ULL << 13) | /* Load page fault */ \
     (1ULL << 15) | /* Store/AMO page fault */ \
     (1ULL << 20) | /* Instruction guest-page fault */ \
     (1ULL << 21) | /* Load guest-page fault */ \
     (1ULL << 22) | /* Virtual instruction */ \
     (1ULL << 23))  /* Store/AMO guest-page fault */

#define OMNIBUS_MIDELEG_HYPERVISOR_MASK \
    ((1ULL << 1)  | /* Supervisor software interrupt */ \
     (1ULL << 2)  | /* VS-mode software interrupt */ \
     (1ULL << 5)  | /* Supervisor timer interrupt */ \
     (1ULL << 6)  | /* VS-mode timer interrupt */ \
     (1ULL << 9)  | /* Supervisor external interrupt */ \
     (1ULL << 10) | /* VS-mode external interrupt */ \
     (1ULL << 12))  /* Supervisor guest external interrupt */

/* opensbi_entry.S reads these fields by offset; the last 8 bytes of its 64-byte slot are its own. */
typedef struct {
    uint32_t hart_id;
    uint64_t csr_mem_mode;
    uint64_t medeleg;
    uint64_t mideleg;
    uint64_t mcounteren;
    uint64_t mmio_smc_base;
    uint64_t mmio_virtio_base;
} omnibus_opensbi_boot_state_t;

void omnibus_opensbi_early_init(omnibus_opensbi_boot_state_t* state, uint32_t hart_id);

#ifdef __cplusplus
}
#endif
