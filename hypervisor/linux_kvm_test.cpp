// Runs a real guest under KVM: it reads the AppleSMC window, kicks the VirtIO window and halts.
// Exit status 77 (reported as "skipped") where there is no usable /dev/kvm.
#include "check.hpp"
#include "linux_kvm_backend.hpp"

int main() {
    using namespace omnibus::compiler;
    using namespace omnibus::hypervisor;
    DynamicJITCache   jit;
    VirtualAppleSMC   smc;
    DrmWaylandBackend compositor(31, 42);
    KvmIoUringRunner  runner(jit, smc, compositor);

    [[maybe_unused]] bool threw = false;
    std::string why;
    try { (void)KvmVm::open(runner, 0x40000000, why); } catch (const std::invalid_argument&) { threw = true; }
#if defined(__linux__)
    CHECK(threw);                                                   // RAM over the MMIO windows is refused
#endif
    auto vm = KvmVm::open(runner, 1 << 20, why);
    if (!vm) { std::printf("[SKIP] no KVM here: %s\n", why.c_str()); return 77; }
#if defined(__linux__) && defined(__x86_64__)
    // 16-bit code with DS based at 0x30000000:  mov al,[0]; mov [0x1010],al; hlt
    const uint8_t code[] = {0xA0, 0x00, 0x00, 0xA2, 0x10, 0x10, 0xF4};
    std::memcpy(vm->ram() + 0x1000, code, sizeof code);
    kvm_sregs s{};
    CHECK(::ioctl(vm->vcpu_fd(), KVM_GET_SREGS, &s) == 0);
    s.cs.base = 0; s.cs.selector = 0; s.ds.base = kAppleSmcBase;
    CHECK(::ioctl(vm->vcpu_fd(), KVM_SET_SREGS, &s) == 0);
    kvm_regs r{};
    r.rip = 0x1000; r.rflags = 2;
    CHECK(::ioctl(vm->vcpu_fd(), KVM_SET_REGS, &r) == 0);
    CHECK(vm->step() == StepResult::Handled && runner.applesmc_traps() == 1);
    CHECK(vm->step() == StepResult::Handled && runner.virtio_traps() == 1 && compositor.commit_count() == 1);
    CHECK(vm->step() == StepResult::Halted);
    CHECK(::ioctl(vm->vcpu_fd(), KVM_GET_REGS, &r) == 0);
    CHECK((r.rax & 0xFF) == 0x02);                                  // first byte of the "REV " key
    std::puts("[PASS] KVM guest: MMIO read, MMIO write, halt");
#else
    std::puts("[PASS] KVM virtual machine created (the guest program is x86 only)");
#endif
}
