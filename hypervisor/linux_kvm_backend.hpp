#pragma once
// One-vCPU virtual machine on /dev/kvm. There is no pretend mode: without KVM, open() says why.
// KVM runs guests of the host's own architecture; x86 and ARM guests on RISC-V go through the
// translator or through QEMU (guest_launcher.hpp).
#include "kvm_runner.hpp"
#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>

#if defined(__linux__)
#include <fcntl.h>
#include <linux/kvm.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#endif

namespace omnibus::hypervisor {

enum class StepResult : uint8_t { Handled, Halted, Shutdown, Unhandled };

class KvmVm {
public:
    static std::unique_ptr<KvmVm> open(KvmIoUringRunner& runner, uint64_t ram_bytes, std::string& why_not, uint64_t ram_base = 0) {
#if defined(__linux__)
        if (ram_bytes == 0 || (ram_bytes & 4095) || (ram_base & 4095)) throw std::invalid_argument("guest RAM must be whole pages");
        if (ram_base < kVirtioBase + 0x1000 && ram_base + ram_bytes > kAppleSmcBase) throw std::invalid_argument("guest RAM overlaps the MMIO windows at 0x30000000");
        std::unique_ptr<KvmVm> vm(new KvmVm(runner));
        auto fail = [&](const char* what) { why_not = std::string(what) + ": " + std::strerror(errno); return nullptr; };
        if ((vm->kvm_ = ::open("/dev/kvm", O_RDWR | O_CLOEXEC)) < 0) return fail("/dev/kvm");
        if (::ioctl(vm->kvm_, KVM_GET_API_VERSION, 0UL) != 12) { why_not = "unexpected KVM API version"; return nullptr; }
        if ((vm->vm_ = ::ioctl(vm->kvm_, KVM_CREATE_VM, 0UL)) < 0) return fail("KVM_CREATE_VM");
        vm->ram_len_ = ram_bytes; vm->ram_base_ = ram_base;
        void* m = ::mmap(nullptr, ram_bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
        if (m == MAP_FAILED) return fail("guest RAM");
        vm->ram_ = static_cast<uint8_t*>(m);
        kvm_userspace_memory_region r{};
        r.guest_phys_addr = ram_base; r.memory_size = ram_bytes; r.userspace_addr = reinterpret_cast<uint64_t>(m);
        if (::ioctl(vm->vm_, KVM_SET_USER_MEMORY_REGION, &r) < 0) return fail("KVM_SET_USER_MEMORY_REGION");
        if ((vm->vcpu_ = ::ioctl(vm->vm_, KVM_CREATE_VCPU, 0UL)) < 0) return fail("KVM_CREATE_VCPU");
        int n = ::ioctl(vm->kvm_, KVM_GET_VCPU_MMAP_SIZE, 0UL);
        if (n < 0) return fail("KVM_GET_VCPU_MMAP_SIZE");
        void* run = ::mmap(nullptr, static_cast<size_t>(n), PROT_READ | PROT_WRITE, MAP_SHARED, vm->vcpu_, 0);
        if (run == MAP_FAILED) return fail("kvm_run");
        vm->run_ = static_cast<kvm_run*>(run); vm->run_len_ = static_cast<size_t>(n);
        return vm;
#else
        (void)runner; (void)ram_bytes; (void)ram_base;
        why_not = "KVM exists only on Linux";
        return nullptr;
#endif
    }
    ~KvmVm() {
#if defined(__linux__)
        if (run_) ::munmap(run_, run_len_);
        if (ram_) ::munmap(ram_, ram_len_);
        for (int fd : {vcpu_, vm_, kvm_}) if (fd >= 0) ::close(fd);
#endif
    }
    KvmVm(const KvmVm&) = delete;
    KvmVm& operator=(const KvmVm&) = delete;

    [[nodiscard]] uint8_t* ram() noexcept { return ram_; }
    [[nodiscard]] int vcpu_fd() const noexcept { return vcpu_; }

    // Runs the guest until its next exit and handles that exit.
    StepResult step() {
#if defined(__linux__)
        while (::ioctl(vcpu_, KVM_RUN, 0UL) < 0)
            if (errno != EINTR && errno != EAGAIN) throw std::runtime_error(std::string("KVM_RUN: ") + std::strerror(errno));
        last_reason_ = run_->exit_reason;
        switch (run_->exit_reason) {
            case KVM_EXIT_HLT: return StepResult::Halted;
            case KVM_EXIT_SHUTDOWN: case KVM_EXIT_SYSTEM_EVENT: return StepResult::Shutdown;
            case KVM_EXIT_MMIO: {
                auto& m = run_->mmio;
                KvmRunExit e{KvmExitReason::Mmio, m.phys_addr, 0, m.len, m.is_write != 0};
                if (m.is_write) std::memcpy(&e.data, m.data, m.len);
                if (!runner_.handle_vcpu_exit(e)) return StepResult::Unhandled;
                if (!m.is_write) std::memcpy(m.data, &e.data, m.len);                  // delivered by the next KVM_RUN
                return StepResult::Handled;
            }
            default: return StepResult::Unhandled;
        }
#else
        return StepResult::Unhandled;
#endif
    }
    [[nodiscard]] uint32_t last_exit_reason() const noexcept { return last_reason_; }

private:
    explicit KvmVm(KvmIoUringRunner& r) noexcept : runner_(r) {}
    [[maybe_unused]] KvmIoUringRunner& runner_;        // the unused ones are used on Linux only
    [[maybe_unused]] int kvm_ = -1, vm_ = -1;
    int      vcpu_ = -1;
    uint8_t* ram_ = nullptr;
    [[maybe_unused]] uint64_t ram_len_ = 0, ram_base_ = 0;
    uint32_t last_reason_ = 0;
#if defined(__linux__)
    kvm_run* run_ = nullptr;
    size_t   run_len_ = 0;
#endif
};

} // namespace omnibus::hypervisor
