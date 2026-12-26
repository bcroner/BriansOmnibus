#include "linux_kvm_backend.hpp"
#include <array>
#include <cassert>
#include <iostream>

int main() {
    using namespace omnibus::compiler;
    using namespace omnibus::hypervisor;

    DynamicJITCache      jit;
    VirtualAppleSMC      smc;
    DrmWaylandBackend    compositor(31, 42);
    KvmIoUringRunner     runner(jit, smc, compositor);
    LinuxKvmIoctlBackend backend(runner);

    auto vm = backend.create_vm_instance(/*guest_ram_bytes=*/16ULL * 1024 * 1024 * 1024, /*allow_emulated_fallback=*/true);
    assert(vm.vm_fd > 0 && vm.vcpu_fd > 0 && vm.uring_fd > 0);

    // Seed JIT cache and step vCPU through a hardware MMU SMC write-trap exit
    constexpr std::array<uint8_t, 4> x86_code = {0x48, 0x01, 0xD8, 0xC3};
    (void)jit.lookup_or_translate(SourceISA::X86_64, 0x104020ULL, x86_code);

    KvmRunExit exit_frame{KvmExitReason::OmnibusSmcIrq, 0x104020ULL, 0, 4, true};
    assert(backend.step_vcpu(vm, exit_frame) && jit.size() == 0);

    LinuxKvmIoctlBackend::destroy_vm_instance(vm);
    assert(vm.vm_fd == -1);

    std::cout << "[PASS] LinuxKvmIoctlBackend: KVM ioctl / io_uring lifecycle and vCPU exit stepping verified.\n";
    return 0;
}
