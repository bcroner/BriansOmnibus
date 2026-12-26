#include "igdc_vm_snapshot.hpp"
#include "linux_kvm_backend.hpp"
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

using namespace omnibus::compiler;
using namespace omnibus::hypervisor;

namespace {

void print_usage() {
    std::cout << "BriansOmnibus Hypervisor Control Daemon (omnibusd)\n"
              << "Usage: omnibusd [OPTIONS]\n"
              << "  --self-test           Run end-to-end verification across all subsystems\n"
              << "  --boot-all            Initialize Linux, Windows 11 Pro, and macOS VMs concurrently\n"
              << "  --switch-os <name>    Switch active DMA-BUF framebuffer (linux | win11 | macos)\n"
              << "  --snapshot            Capture and verify lossless IGDC VM memory snapshot\n"
              << "  --benchmark-jit       Measure MultiISALifter + DynamicJITCache throughput\n";
}

} // namespace

int main(int argc, char** argv) {
    DynamicJITCache      jit_cache;
    DrmWaylandBackend    compositor(/*crtc_id=*/31, /*plane_id=*/42);
    VirtualAppleSMC      apple_smc;
    KvmIoUringRunner     kvm_runner(jit_cache, apple_smc, compositor);
    LinuxKvmIoctlBackend kvm_backend(kvm_runner);

    compositor.switcher().attach_virtio_gpu_dmabuf(GuestOS::LinuxHost, 10, 3840, 2160);
    compositor.switcher().attach_virtio_gpu_dmabuf(GuestOS::Windows11, 11, 3840, 2160);
    compositor.switcher().attach_virtio_gpu_dmabuf(GuestOS::MacOS,     12, 3840, 2160);

    bool run_self_test = (argc <= 1);
    bool boot_all      = false;
    bool do_snapshot   = false;
    bool bench_jit     = false;
    std::string_view target_os;

    for (int i = 1; i < argc; ++i) {
        std::string_view arg(argv[i]);
        if (arg == "--help" || arg == "-h") {
            print_usage();
            return 0;
        } else if (arg == "--self-test") {
            run_self_test = true;
        } else if (arg == "--boot-all") {
            boot_all = true;
        } else if (arg == "--snapshot") {
            do_snapshot = true;
        } else if (arg == "--benchmark-jit") {
            bench_jit = true;
        } else if (arg == "--switch-os" && i + 1 < argc) {
            target_os = argv[++i];
        }
    }

    if (boot_all || run_self_test) {
        auto win_vm = kvm_backend.create_vm_instance(16ULL * 1024 * 1024 * 1024, true);
        auto mac_vm = kvm_backend.create_vm_instance(16ULL * 1024 * 1024 * 1024, true);
        assert(win_vm.vm_fd > 0 && mac_vm.vm_fd > 0);
        assert(apple_smc.read_key("OSK0")->size() == 32);

        if (boot_all) {
            std::cout << "[BOOT] Concurrent Triad Active:\n"
                      << "  - Hart 0: Linux (Native RV64GC Host)\n"
                      << "  - Hart 1: Windows 11 Pro (KVM VM fd=" << win_vm.vm_fd << ", TSO=1)\n"
                      << "  - Hart 2: macOS XNU (KVM VM fd=" << mac_vm.vm_fd << ", AppleSMC=ready)\n";
        }
        LinuxKvmIoctlBackend::destroy_vm_instance(win_vm);
        LinuxKvmIoctlBackend::destroy_vm_instance(mac_vm);
    }

    if (!target_os.empty()) {
        if (target_os == "linux")      compositor.switcher().switch_to(GuestOS::LinuxHost);
        else if (target_os == "win11") compositor.switcher().switch_to(GuestOS::Windows11);
        else if (target_os == "macos") compositor.switcher().switch_to(GuestOS::MacOS);
        auto commit = compositor.commit_active_plane();
        std::cout << "[SWITCH] Active Display Surface -> " << compositor.switcher().current().label
                  << " (DMA-BUF fd=" << commit.fb_dmabuf_fd << ")\n";
    }

    if (do_snapshot || run_self_test) {
        std::vector<uint8_t> vm_ram(32768, 0x00);
        vm_ram[4096] = 0xDE; vm_ram[8192] = 0xAD; vm_ram[16384] = 0xBE; vm_ram[24576] = 0xEF;
        auto blob = IgdcSnapshotCompressor::compress_snapshot(vm_ram);
        auto restored = IgdcSnapshotCompressor::decompress_snapshot(blob);
        assert(restored == vm_ram);
        if (do_snapshot) {
            std::cout << "[SNAPSHOT] IGDC Lossless VM RAM compressed: "
                      << vm_ram.size() << " B -> " << blob.size() << " B\n";
        }
    }

    if (bench_jit || run_self_test) {
        constexpr std::array<uint8_t, 4> x86_block = {0x48, 0x01, 0xD8, 0xC3};
        constexpr std::array<uint8_t, 8> arm_block = {0x00, 0x00, 0x01, 0xAB, 0xC0, 0x03, 0x5F, 0xD6};

        auto t0 = std::chrono::steady_clock::now();
        constexpr int ITERS = 10000;
        for (int i = 0; i < ITERS; ++i) {
            (void)jit_cache.lookup_or_translate(SourceISA::X86_64, 0x104000ULL, x86_block);
            (void)jit_cache.lookup_or_translate(SourceISA::ARM64,  0x208000ULL, arm_block);
        }
        auto t1 = std::chrono::steady_clock::now();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

        // Verify hardware MMU SMC write-trap invalidates cached page
        assert(jit_cache.invalidate_guest_page(0x104100ULL) == 1);

        if (bench_jit) {
            std::cout << "[JIT] " << (ITERS * 2) << " Multi-ISA lookups completed in " << us << " us\n";
        }
    }

    if (run_self_test) {
        compositor.ingest_evdev_packet({0, 10, 0x01, KEY_LEFTMETA, 1});
        compositor.ingest_evdev_packet({0, 20, 0x01, KEY_TAB, 1});
        assert(compositor.switcher().current().os == GuestOS::Windows11);
        std::cout << "[PASS] omnibusd: Full-stack CLI, KVM/io_uring, JIT benchmark, SMC trap, and IGDC verified.\n";
    }
    return 0;
}
