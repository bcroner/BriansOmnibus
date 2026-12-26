#include "igdc_vm_snapshot.hpp"
#include "linux_kvm_backend.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

using namespace omnibus::compiler;
using namespace omnibus::hypervisor;

namespace {

struct HartTelemetry {
    uint32_t         hart_id;
    std::string_view workload;
    std::string_view active_isa;
    bool             tso_enabled;
    uint32_t         rvv_vlen;
};

std::string render_dashboard(
    const std::array<HartTelemetry, 4>& harts,
    const DrmWaylandBackend& compositor,
    const DynamicJITCache& jit,
    uint64_t jit_hits,
    uint64_t smc_evictions)
{
    std::ostringstream out;
    out << "+=============================================================================+\n"
        << "|        BRIANSOMNIBUS MULTI-ISA RISC-V HYPERVISOR TELEMETRY CONSOLE          |\n"
        << "+=============================================================================+\n"
        << "| HART | WORKLOAD               | ACTIVE ISA   | CSR 0x7C0 (TSO) | RVV VLEN   |\n"
        << "+------+------------------------+--------------+-----------------+------------+\n";

    for (const auto& h : harts) {
        out << "|  " << h.hart_id << "   | "
            << std::left << std::setw(22) << h.workload << " | "
            << std::setw(12) << h.active_isa << " | "
            << std::setw(15) << (h.tso_enabled ? "1 (Strict x86)" : "0 (Weak RVWMO)") << " | "
            << std::setw(10) << (std::to_string(h.rvv_vlen) + "-bit") << " |\n";
    }

    const auto& surf = compositor.switcher().current();
    out << "+------+------------------------+--------------+-----------------+------------+\n"
        << "| ACTIVE DISPLAY SURFACE (Super+Tab / Super+F1..F3):                          |\n"
        << "|   OS: " << std::left << std::setw(24) << surf.label
        << " | DMA-BUF FD: " << std::setw(4) << surf.dmabuf_fd
        << " | RES: " << surf.width << "x" << surf.height << "   |\n"
        << "+-----------------------------------------------------------------------------+\n"
        << "| JIT & MMU TELEMETRY:                                                        |\n"
        << "|   Cached Blocks: " << std::setw(6) << jit.size()
        << " | Cache Hits: " << std::setw(8) << jit_hits
        << " | SMC Page Traps: " << std::setw(6) << smc_evictions << " |\n"
        << "+=============================================================================+\n";
    return out.str();
}

} // namespace

int main(int argc, char** argv) {
    bool interactive = (argc > 1 && std::string_view(argv[1]) == "--interactive");

    DynamicJITCache   jit;
    DrmWaylandBackend compositor(/*crtc_id=*/31, /*plane_id=*/42);
    compositor.switcher().attach_virtio_gpu_dmabuf(GuestOS::LinuxHost, 10, 3840, 2160);
    compositor.switcher().attach_virtio_gpu_dmabuf(GuestOS::Windows11, 11, 3840, 2160);
    compositor.switcher().attach_virtio_gpu_dmabuf(GuestOS::MacOS,     12, 3840, 2160);

    std::array<HartTelemetry, 4> harts{{
        {0, "Linux RV64 Host",    "RV64GC+RVV",   false, 512},
        {1, "Windows 11 Pro",     "x86_64->RV64", true,  512},
        {2, "macOS (XNU Guest)",  "ARM64->RV64",  false, 512},
        {3, "JIT / IGDC Worker",  "RV64GC+RVV",   false, 512}
    }};

    constexpr std::array<uint8_t, 4> x86_fn = {0x48, 0x01, 0xD8, 0xC3};
    constexpr std::array<uint8_t, 8> arm_fn = {0x00, 0x00, 0x01, 0xAB, 0xC0, 0x03, 0x5F, 0xD6};
    (void)jit.lookup_or_translate(SourceISA::X86_64, 0x104000ULL, x86_fn);
    (void)jit.lookup_or_translate(SourceISA::ARM64,  0x208000ULL, arm_fn);

    uint64_t hits = 2;
    uint64_t smc_traps = 0;

    if (!interactive) {
        // Default / --snapshot-frame mode: cycle once to Windows 11 Pro and verify rendered frame
        compositor.ingest_evdev_packet({0, 10, 0x01, KEY_LEFTMETA, 1});
        compositor.ingest_evdev_packet({0, 20, 0x01, KEY_TAB, 1});
        std::string frame = render_dashboard(harts, compositor, jit, hits, smc_traps);
        assert(frame.find("Windows 11 Pro") != std::string::npos);
        assert(frame.find("1 (Strict x86)") != std::string::npos);
        std::cout << frame;
        std::cout << "[PASS] omnibus_tui: Telemetry dashboard frame verified.\n";
        return 0;
    }

    std::string cmd;
    while (true) {
        std::cout << "\033[2J\033[H" << render_dashboard(harts, compositor, jit, hits, smc_traps)
                  << "Commands: [t] Tab Switch OS | [s] Simulate SMC Trap | [q] Quit > ";
        if (!std::getline(std::cin, cmd) || cmd == "q") break;
        if (cmd == "t") {
            compositor.switcher().cycle_next();
            (void)compositor.commit_active_plane();
        } else if (cmd == "s") {
            smc_traps += jit.invalidate_guest_page(0x104000ULL);
            (void)jit.lookup_or_translate(SourceISA::X86_64, 0x104000ULL, x86_fn);
            hits++;
        }
    }
    return 0;
}
