#pragma once
#include "drm_wayland_backend.hpp"
#include "jit_cache.hpp"
#include "virtual_applesmc.hpp"
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace omnibus::hypervisor {

// Linux <linux/kvm.h> exit reasons & custom BriansOmnibus MMU SMC trap code
enum class KvmExitReason : uint32_t {
    Unknown       = 0,
    Mmio          = 6,   // KVM_EXIT_MMIO (VirtIO / AppleSMC trap)
    SystemEvent   = 24,  // KVM_EXIT_SYSTEM_EVENT
    OmnibusSmcIrq = 0x7C0 // Hardware MMU self-modifying code write-trap
};

struct KvmRunExit {
    KvmExitReason reason;
    uint64_t      phys_addr;
    uint64_t      data;
    uint32_t      len;
    bool          is_write;
};

struct IoUringSqe {
    uint8_t  opcode;
    int32_t  fd;
    uint64_t off;
    uint64_t addr;
    uint32_t len;
    uint64_t user_data;
};

struct IoUringCqe {
    uint64_t user_data;
    int32_t  res;
};

// Coordinates KVM vCPU exits with DynamicJITCache SMC invalidation, AppleSMC MMIO, and io_uring async queues
class KvmIoUringRunner {
public:
    KvmIoUringRunner(
        compiler::DynamicJITCache& jit,
        VirtualAppleSMC& smc,
        DrmWaylandBackend& compositor) noexcept
        : jit_(jit), smc_(smc), compositor_(compositor) {}

    void submit_uring_sqe(const IoUringSqe& sqe) {
        sq_ring_.push_back(sqe);
    }

    // Drains pending io_uring SQEs into CQEs (non-blocking async I/O loop)
    size_t poll_uring_completions() {
        size_t processed = sq_ring_.size();
        for (const auto& sqe : sq_ring_) {
            cq_ring_.push_back(IoUringCqe{.user_data = sqe.user_data, .res = static_cast<int32_t>(sqe.len)});
        }
        sq_ring_.clear();
        return processed;
    }

    // Dispatches a single KVM_RUN vCPU exit
    bool handle_vcpu_exit(KvmRunExit& exit) {
        vcpu_exit_count_++;
        switch (exit.reason) {
            case KvmExitReason::OmnibusSmcIrq:
                // Hardware MMU detected guest write to JIT-translated page -> invalidate immediately
                smc_evictions_ += jit_.invalidate_guest_page(exit.phys_addr);
                return true;

            case KvmExitReason::Mmio:
                if ((exit.phys_addr & ~0xFFFULL) == 0x30000000ULL) {
                    // AppleSMC MMIO window (0x3000_0000)
                    if (!exit.is_write) {
                        auto rev = smc_.read_key("REV ");
                        exit.data = (rev && !rev->empty()) ? (*rev)[0] : 0;
                    }
                    applesmc_traps_++;
                    return true;
                }
                if ((exit.phys_addr & ~0xFFFULL) == 0x30001000ULL) {
                    // VirtIO-GPU / Blk MMIO window (0x3000_1000) -> commit active plane on queue kick
                    if (exit.is_write) {
                        compositor_.commit_active_plane();
                    }
                    virtio_traps_++;
                    return true;
                }
                return false;

            case KvmExitReason::SystemEvent:
                return false;

            default:
                return false;
        }
    }

    [[nodiscard]] size_t cqe_pending() const noexcept { return cq_ring_.size(); }
    [[nodiscard]] uint64_t smc_evictions() const noexcept { return smc_evictions_; }
    [[nodiscard]] uint64_t applesmc_traps() const noexcept { return applesmc_traps_; }
    [[nodiscard]] uint64_t virtio_traps() const noexcept { return virtio_traps_; }

private:
    compiler::DynamicJITCache& jit_;
    VirtualAppleSMC&           smc_;
    DrmWaylandBackend&         compositor_;
    std::vector<IoUringSqe>    sq_ring_;
    std::vector<IoUringCqe>    cq_ring_;
    uint64_t                   vcpu_exit_count_ = 0;
    uint64_t                   smc_evictions_   = 0;
    uint64_t                   applesmc_traps_  = 0;
    uint64_t                   virtio_traps_    = 0;
};

} // namespace omnibus::hypervisor
