#include "kvm_runner.hpp"
#include <array>
#include <cassert>
#include <iostream>

int main() {
    using namespace omnibus::compiler;
    using namespace omnibus::hypervisor;

    DynamicJITCache   jit;
    VirtualAppleSMC   smc;
    DrmWaylandBackend compositor(31, 42);
    KvmIoUringRunner  runner(jit, smc, compositor);

    // Seed JIT cache with x86_64 guest page 0x104000
    constexpr std::array<uint8_t, 4> x86_code = {0x48, 0x01, 0xD8, 0xC3};
    (void)jit.lookup_or_translate(SourceISA::X86_64, 0x104020ULL, x86_code);
    assert(jit.size() == 1);

    // 1. Hardware MMU SMC write-trap exit -> evicts JIT translation cache entry
    KvmRunExit smc_exit{KvmExitReason::OmnibusSmcIrq, 0x104020ULL, 0, 4, true};
    assert(runner.handle_vcpu_exit(smc_exit) && runner.smc_evictions() == 1 && jit.size() == 0);

    // 2. AppleSMC MMIO read exit (0x30000000) -> returns REV key byte
    KvmRunExit smc_mmio{KvmExitReason::Mmio, 0x30000000ULL, 0, 4, false};
    assert(runner.handle_vcpu_exit(smc_mmio) && smc_mmio.data == 0x02 && runner.applesmc_traps() == 1);

    // 3. VirtIO-GPU MMIO kick exit (0x30001010) -> triggers DRM atomic plane commit
    KvmRunExit virtio_mmio{KvmExitReason::Mmio, 0x30001010ULL, 1, 4, true};
    assert(runner.handle_vcpu_exit(virtio_mmio) && runner.virtio_traps() == 1 && compositor.commit_count() == 1);

    // 4. Async io_uring SQE -> CQE submission & completion
    runner.submit_uring_sqe({1, 10, 0, 0x80000000ULL, 4096, 0xBEEFULL});
    assert(runner.poll_uring_completions() == 1 && runner.cqe_pending() == 1);

    std::cout << "[PASS] KvmIoUringRunner: KVM exits, MMU SMC traps, MMIO routing, and io_uring loop verified.\n";
    return 0;
}
