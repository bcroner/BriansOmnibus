#pragma once
// Handles guest exits: SMC traps drop stale translations, MMIO goes to AppleSMC or VirtIO.
#include "drm_wayland_backend.hpp"
#include "io_uring_queue.hpp"
#include "jit_cache.hpp"
#include "virtual_applesmc.hpp"
#include <cstdint>
#include <vector>

namespace omnibus::hypervisor {

constexpr uint64_t kAppleSmcBase = 0x30000000ULL;
constexpr uint64_t kVirtioBase   = 0x30001000ULL;

enum class KvmExitReason : uint32_t {
    Unknown       = 0,
    Mmio          = 6,      // KVM_EXIT_MMIO
    SystemEvent   = 24,     // KVM_EXIT_SYSTEM_EVENT
    OmnibusSmcIrq = 0x7C0   // SMC trap from an Omnibus hart (mcause 24, unit at 0x2000_0000); not a KVM code
};

struct KvmRunExit {
    KvmExitReason reason = KvmExitReason::Unknown;
    uint64_t      phys_addr = 0;
    uint64_t      data = 0;
    uint32_t      len = 0;
    bool          is_write = false;
};

class KvmIoUringRunner {
public:
    KvmIoUringRunner(compiler::DynamicJITCache& jit, VirtualAppleSMC& smc, DrmWaylandBackend& compositor)
        : jit_(jit), smc_(smc), compositor_(compositor) {}

    [[nodiscard]] IoUringQueue& io() noexcept { return io_; }

    // Returns false for an exit nothing here handles. For an MMIO read, `data` holds the answer.
    bool handle_vcpu_exit(KvmRunExit& exit) {
        ++vcpu_exit_count_;
        switch (exit.reason) {
            case KvmExitReason::OmnibusSmcIrq:
                smc_evictions_ += jit_.invalidate_guest_page(exit.phys_addr);
                return true;
            case KvmExitReason::Mmio:
                if ((exit.phys_addr & ~0xFFFULL) == kAppleSmcBase) {
                    if (!exit.is_write) {
                        auto rev = smc_.read_key("REV ");
                        exit.data = (rev && !rev->empty()) ? (*rev)[0] : 0;
                    }
                    ++applesmc_traps_;
                    return true;
                }
                if ((exit.phys_addr & ~0xFFFULL) == kVirtioBase) {
                    if (exit.is_write) (void)compositor_.commit_active_plane();       // queue kick
                    else exit.data = 0;
                    ++virtio_traps_;
                    return true;
                }
                return false;
            default:
                return false;
        }
    }

    [[nodiscard]] uint64_t exits() const noexcept { return vcpu_exit_count_; }
    [[nodiscard]] uint64_t smc_evictions() const noexcept { return smc_evictions_; }
    [[nodiscard]] uint64_t applesmc_traps() const noexcept { return applesmc_traps_; }
    [[nodiscard]] uint64_t virtio_traps() const noexcept { return virtio_traps_; }

private:
    compiler::DynamicJITCache& jit_;
    VirtualAppleSMC&           smc_;
    DrmWaylandBackend&         compositor_;
    IoUringQueue               io_;
    uint64_t                   vcpu_exit_count_ = 0;
    uint64_t                   smc_evictions_   = 0;
    uint64_t                   applesmc_traps_  = 0;
    uint64_t                   virtio_traps_    = 0;
};

} // namespace omnibus::hypervisor
