#include "drm_wayland_backend.hpp"
#include "igdc_vm_snapshot.hpp"
#include "jit_cache.hpp"
#include "virtual_applesmc.hpp"
#include <array>
#include <cassert>
#include <cstring>
#include <iostream>
#include <string_view>
#include <vector>

using namespace omnibus::compiler;
using namespace omnibus::hypervisor;

int main(int argc, char** argv) {
    bool self_test = (argc > 1 && std::string_view(argv[1]) == "--self-test");

    // 1. Initialize unified Multi-ISA JIT Cache, DRM/Wayland OS Switcher, and Virtual AppleSMC
    DynamicJITCache   jit_cache;
    DrmWaylandBackend compositor(/*crtc_id=*/31, /*plane_id=*/42);
    VirtualAppleSMC   apple_smc;

    compositor.switcher().attach_virtio_gpu_dmabuf(GuestOS::LinuxHost, 10, 3840, 2160);
    compositor.switcher().attach_virtio_gpu_dmabuf(GuestOS::Windows11, 11, 3840, 2160);
    compositor.switcher().attach_virtio_gpu_dmabuf(GuestOS::MacOS,     12, 3840, 2160);

    // 2. Lift Windows x86_64 & macOS ARM64 blocks into RV64GC translation cache
    constexpr std::array<uint8_t, 4> win_x86_block = {0x48, 0x01, 0xD8, 0xC3};
    constexpr std::array<uint8_t, 8> mac_arm_block = {0x00, 0x00, 0x01, 0xAB, 0xC0, 0x03, 0x5F, 0xD6};

    const auto& win_entry = jit_cache.lookup_or_translate(SourceISA::X86_64, 0xFFFF800000104020ULL, win_x86_block);
    const auto& mac_entry = jit_cache.lookup_or_translate(SourceISA::ARM64,  0xFFFFFF8000208000ULL, mac_arm_block);
    assert(!win_entry.host_rv64_code.empty() && !mac_entry.host_rv64_code.empty());
    assert(jit_cache.size() == 2);

    // 3. Simulate hardware MMU SMC write-trap invalidating patched Windows kernel code page
    size_t evicted = jit_cache.invalidate_guest_page(0xFFFF800000104100ULL);
    assert(evicted == 1 && jit_cache.size() == 1);

    // 4. Simulate live Super+Tab cycling across Linux -> Windows 11 Pro -> macOS
    compositor.ingest_evdev_packet({0, 10, 0x01, KEY_LEFTMETA, 1});
    compositor.ingest_evdev_packet({0, 20, 0x01, KEY_TAB, 1});
    assert(compositor.switcher().current().os == GuestOS::Windows11);

    compositor.ingest_evdev_packet({0, 30, 0x01, KEY_TAB, 1});
    assert(compositor.switcher().current().os == GuestOS::MacOS);
    assert(apple_smc.read_key("OSK0")->size() == 32);

    // 5. Capture & verify lossless IGDC VM state snapshot
    std::vector<uint8_t> vm_state(8192, 0x00);
    vm_state[4096] = 0x42;
    auto compressed = IgdcSnapshotCompressor::compress_snapshot(vm_state);
    assert(IgdcSnapshotCompressor::decompress_snapshot(compressed) == vm_state);

    if (self_test) {
        std::cout << "[PASS] omnibusd: Full-stack Multi-ISA JIT, SMC trap, Super+Tab compositor, and IGDC snapshot verified.\n";
    } else {
        std::cout << "BriansOmnibus Daemon (omnibusd) active. Active OS: "
                  << compositor.switcher().current().label << "\n";
    }
    return 0;
}
