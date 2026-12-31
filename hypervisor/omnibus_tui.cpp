#include "kvm_runner.hpp"
#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>

using namespace omnibus::compiler;
using namespace omnibus::hypervisor;

namespace {

// How the firmware assigns the harts (opensbi_platform.c). This is the plan, not a measurement.
struct HartTelemetry {
    uint32_t         hart_id;
    std::string_view workload;
    std::string_view active_isa;
    bool             tso_enabled;
    uint32_t         rvv_vlen;
};

std::string render_dashboard(const std::array<HartTelemetry, 4>& harts, const DrmWaylandBackend& compositor,
                             const DynamicJITCache& jit, const KvmIoUringRunner& runner) {
    constexpr size_t kWidth = 77;
    std::string out;
    auto rule = [&](char c) { out += '+' + std::string(kWidth, c) + "+\n"; };
    auto row = [&](std::string text) { text.resize(kWidth, ' '); out += '|' + text + "|\n"; };
    auto cell = [](std::string_view v, size_t w) { std::string s(v); s.resize(w, ' '); return s; };
    rule('=');
    row(" BRIANSOMNIBUS: hart plan and translation cache (no virtual machines involved)");
    rule('=');
    row(" HART | WORKLOAD       | GUEST CODE     | CSR 0x7C0 (memory order) | VLEN");
    rule('-');
    for (const auto& h : harts)
        row("  " + std::to_string(h.hart_id) + "   | " + cell(h.workload, 14) + " | " + cell(h.active_isa, 14) + " | " +
            cell(h.tso_enabled ? "1 (total store order)" : "0 (RVWMO)", 24) + " | " + std::to_string(h.rvv_vlen));
    rule('-');
    const auto& surf = compositor.switcher().current();
    row(" Surface: " + std::string(surf.label) + ", " + std::to_string(surf.width) + "x" + std::to_string(surf.height) +
        (surf.dmabuf_fd < 0 ? " (nothing attached)" : ""));
    row(" Translated blocks: " + std::to_string(jit.size()) + "   cache hits: " + std::to_string(jit.hits()) +
        "   misses: " + std::to_string(jit.misses()) + "   dropped by SMC traps: " + std::to_string(runner.smc_evictions()));
    rule('=');
    return out;
}

} // namespace

int main(int argc, char** argv) {
    bool interactive = argc > 1 && std::string_view(argv[1]) == "--interactive";
    if (argc > 1 && !interactive && std::string_view(argv[1]) != "--snapshot-frame") {
        std::cerr << "Usage: omnibus_tui [--snapshot-frame | --interactive]\n";
        return 2;
    }
    DynamicJITCache   jit;
    VirtualAppleSMC   smc;
    DrmWaylandBackend compositor(/*crtc_id=*/31, /*plane_id=*/42);
    KvmIoUringRunner  runner(jit, smc, compositor);

    constexpr std::array<HartTelemetry, 4> harts{{
        {0, "Linux",             "RV64",         false, 512},
        {1, "x86-64 guests",     "x86_64->RV64", true,  512},
        {2, "ARM64 guests",      "ARM64->RV64",  false, 512},
        {3, "Translator",        "RV64",         false, 512}
    }};
    constexpr std::array<uint8_t, 4> x86_fn = {0x48, 0x01, 0xD8, 0xC3};
    constexpr std::array<uint8_t, 8> arm_fn = {0x00, 0x00, 0x01, 0xAB, 0xC0, 0x03, 0x5F, 0xD6};
    auto run_blocks = [&] {
        (void)jit.lookup_or_translate(SourceISA::X86_64, 0x104000ULL, x86_fn);
        (void)jit.lookup_or_translate(SourceISA::ARM64, 0x208000ULL, arm_fn);
    };
    run_blocks();
    if (!interactive) {
        run_blocks();
        std::cout << render_dashboard(harts, compositor, jit, runner);
        return 0;
    }
    std::string cmd;
    while (true) {
        std::cout << "\033[2J\033[H" << render_dashboard(harts, compositor, jit, runner)
                  << "[t] next surface  [r] run both blocks  [s] guest writes its x86 code page  [q] quit > " << std::flush;
        if (!std::getline(std::cin, cmd) || cmd == "q") break;
        if (cmd == "t") { compositor.switcher().cycle_next(); (void)compositor.commit_active_plane(); }
        else if (cmd == "r") run_blocks();
        else if (cmd == "s") { KvmRunExit e{KvmExitReason::OmnibusSmcIrq, 0x104000ULL, 0, 4, true}; (void)runner.handle_vcpu_exit(e); }
    }
    return 0;
}
