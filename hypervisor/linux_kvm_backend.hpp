#pragma once
#include "kvm_runner.hpp"
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <string>

#if defined(__linux__)
#include <fcntl.h>
#include <linux/io_uring.h>
#include <linux/kvm.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>
#endif

namespace omnibus::hypervisor {

struct KvmVmDescriptor {
    int      kvm_fd   = -1;
    int      vm_fd    = -1;
    int      vcpu_fd  = -1;
    int      uring_fd = -1;
    uint64_t ram_size = 0;
    bool     emulated = false;
};

// Native Linux /dev/kvm ioctl & io_uring syscall wrapper with macOS/non-KVM dry-run fallback
class LinuxKvmIoctlBackend {
public:
    explicit LinuxKvmIoctlBackend(KvmIoUringRunner& runner) noexcept : runner_(runner) {}

    [[nodiscard]] KvmVmDescriptor create_vm_instance(uint64_t guest_ram_bytes, bool allow_emulated_fallback = true) {
        KvmVmDescriptor desc{.ram_size = guest_ram_bytes};

#if defined(__linux__)
        int kvm_fd = ::open("/dev/kvm", O_RDWR | O_CLOEXEC);
        if (kvm_fd >= 0) {
            int vm_fd = ::ioctl(kvm_fd, KVM_CREATE_VM, 0UL);
            if (vm_fd < 0) {
                ::close(kvm_fd);
                throw std::runtime_error("KVM_CREATE_VM ioctl failed");
            }
            int vcpu_fd = ::ioctl(vm_fd, KVM_CREATE_VCPU, 0UL);
            if (vcpu_fd < 0) {
                ::close(vm_fd);
                ::close(kvm_fd);
                throw std::runtime_error("KVM_CREATE_VCPU ioctl failed");
            }

            io_uring_params params{};
            int uring_fd = static_cast<int>(::syscall(__NR_io_uring_setup, 64U, &params));

            desc.kvm_fd   = kvm_fd;
            desc.vm_fd    = vm_fd;
            desc.vcpu_fd  = vcpu_fd;
            desc.uring_fd = uring_fd;
            desc.emulated = false;
            return desc;
        }
#endif
        if (!allow_emulated_fallback) {
            throw std::runtime_error("/dev/kvm unavailable and emulated fallback disabled");
        }
        // Deterministic dry-run descriptors for macOS host development & containerized CI without /dev/kvm
        desc.kvm_fd   = 100;
        desc.vm_fd    = 101;
        desc.vcpu_fd  = 102;
        desc.uring_fd = 103;
        desc.emulated = true;
        return desc;
    }

    // Executes one KVM_RUN cycle (real ioctl on hardware /dev/kvm, or dispatches synthetic exit in dry-run mode)
    bool step_vcpu(const KvmVmDescriptor& desc, KvmRunExit& exit_frame) {
#if defined(__linux__)
        if (!desc.emulated && desc.vcpu_fd >= 0) {
            int ret = ::ioctl(desc.vcpu_fd, KVM_RUN, 0UL);
            if (ret < 0) return false;
        }
#else
        (void)desc;
#endif
        return runner_.handle_vcpu_exit(exit_frame);
    }

    static void destroy_vm_instance(KvmVmDescriptor& desc) noexcept {
#if defined(__linux__)
        if (!desc.emulated) {
            if (desc.uring_fd >= 0) ::close(desc.uring_fd);
            if (desc.vcpu_fd  >= 0) ::close(desc.vcpu_fd);
            if (desc.vm_fd    >= 0) ::close(desc.vm_fd);
            if (desc.kvm_fd   >= 0) ::close(desc.kvm_fd);
        }
#endif
        desc.kvm_fd = desc.vm_fd = desc.vcpu_fd = desc.uring_fd = -1;
    }

private:
    KvmIoUringRunner& runner_;
};

} // namespace omnibus::hypervisor
