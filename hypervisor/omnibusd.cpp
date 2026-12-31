// omnibusd: starts guests, snapshots memory images, switches surfaces on hotkeys, reports what this
// machine can do.
#include "guest_launcher.hpp"
#include "igdc_vm_snapshot.hpp"
#include "linux_kvm_backend.hpp"
#include <array>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <string_view>
#include <vector>
#if defined(__linux__)
#include <fcntl.h>
#endif

using namespace omnibus::compiler;
using namespace omnibus::hypervisor;

namespace {

constexpr char kUsage[] =
    "Usage: omnibusd COMMAND\n"
    "  --status                    what this machine offers: KVM, io_uring, guest files\n"
    "  --boot GUEST [--dry-run]    start linux or win11 in QEMU and wait for it (see guest_launcher.hpp for the files)\n"
    "  --boot-all [--dry-run]      start every guest whose files are present\n"
    "  --snapshot IN OUT           compress a raw memory image\n"
    "  --restore IN OUT            restore it\n"
    "  --hotkeys /dev/input/eventN print surface switches for Super+Tab and Super+F1..F3\n"
    "  --benchmark-jit             time translation and cached lookup of one small x86 function\n";

std::vector<uint8_t> read_file(const std::string& p) {
    std::ifstream in(p, std::ios::binary);
    if (!in) throw std::runtime_error("cannot read " + p);
    return {std::istreambuf_iterator<char>(in), {}};
}
void write_file(const std::string& p, const std::vector<uint8_t>& b) {
    std::ofstream out(p, std::ios::binary);
    out.write(reinterpret_cast<const char*>(b.data()), static_cast<std::streamsize>(b.size()));
    out.close();
    if (!out) throw std::runtime_error("cannot write " + p);
}

int status() {
    DynamicJITCache jit; VirtualAppleSMC smc; DrmWaylandBackend comp(0, 0); KvmIoUringRunner runner(jit, smc, comp);
    std::string why;
    auto vm = KvmVm::open(runner, 1 << 20, why);
    std::cout << "KVM:      " << (vm ? "yes" : "no (" + why + ")") << "\nio_uring: " << (runner.io().uses_kernel_ring() ? "yes" : "no (synchronous file I/O)") << '\n';
    for (auto g : {"linux", "win11", "macos"}) {
        auto p = GuestLauncher().plan(g);
        std::cout << g << ":" << std::string(9 - std::strlen(g), ' ') << (p.missing.empty() ? "ready" : p.missing) << '\n';
    }
    return 0;
}

int boot(const std::vector<std::string>& guests, bool all, bool dry) {
    GuestLauncher launcher;
    std::vector<std::pair<std::string, pid_t>> running;
    int rc = 0, planned = 0;
    for (auto& g : guests) {
        auto p = launcher.plan(g);
        if (dry) for (auto& h : p.helpers) std::cout << GuestLauncher::shell_line(h) << '\n';
        if (dry && !p.command.empty()) { std::cout << GuestLauncher::shell_line(p.command) << '\n'; ++planned; }
        if (!p.missing.empty()) { std::cerr << g << ": " << p.missing << '\n'; if (!all) rc = 1; continue; }
        if (dry) continue;
        try { running.emplace_back(g, GuestLauncher::start(p)); std::cerr << g << ": started, pid " << running.back().second << '\n'; }
        catch (const std::exception& e) { std::cerr << g << ": " << e.what() << '\n'; rc = 1; }
    }
    for (auto& [g, pid] : running) { int s = GuestLauncher::wait(pid); std::cerr << g << ": exited with status " << s << '\n'; if (s) rc = 1; }
    if (all && !dry && running.empty()) { std::cerr << "no guest could be started\n"; return 1; }
    return dry && planned ? 0 : rc;
}

int benchmark() {
    constexpr std::array<uint8_t, 6> fn = {0x48, 0x01, 0xD8, 0x72, 0xFB, 0xC3};
    constexpr int kMiss = 2000, kHit = 1000000;
    auto ns = [](auto a, auto b, int n) { return std::chrono::duration<double, std::nano>(b - a).count() / n; };
    DynamicJITCache jit;
    auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < kMiss; ++i) (void)jit.lookup_or_translate(SourceISA::X86_64, 0x1000ull * static_cast<unsigned>(i + 1), fn);
    auto t1 = std::chrono::steady_clock::now();
    for (int i = 0; i < kHit; ++i) (void)jit.lookup_or_translate(SourceISA::X86_64, 0x1000, fn);
    auto t2 = std::chrono::steady_clock::now();
    if (jit.misses() != kMiss || jit.hits() != kHit) throw std::logic_error("translation cache miscounted");
    std::cout << "translate 3 instructions: " << ns(t0, t1, kMiss) << " ns; cached lookup: " << ns(t1, t2, kHit) << " ns\n";
    return 0;
}

int hotkeys(const std::string& dev) {
#if defined(__linux__)
    int fd = ::open(dev.c_str(), O_RDONLY | O_CLOEXEC);
    if (fd < 0) throw std::runtime_error(dev + ": " + std::strerror(errno));
    DrmWaylandBackend comp(0, 0);
    comp.set_sink([&](const DrmAtomicCommit&) { std::cout << comp.switcher().current().label << std::endl; return true; });
    for (int i = 0; i < 3; ++i) comp.switcher().attach_virtio_gpu_dmabuf(static_cast<GuestOS>(i), i, 3840, 2160);   // names only: nothing is displayed
    while (comp.pump_evdev(fd) != 0) {}
    ::close(fd);
    return 0;
#else
    throw std::runtime_error(dev + ": evdev exists only on Linux");
#endif
}

int run(int argc, char** argv) {
    std::vector<std::string> a(argv + 1, argv + argc);
    bool dry = false;
    std::erase_if(a, [&](const std::string& s) { bool d = s == "--dry-run"; dry |= d; return d; });
    if (a.empty()) { std::cerr << kUsage; return 2; }
    const std::string& c = a[0];
    auto want = [&](size_t n) { if (a.size() != n + 1) throw std::invalid_argument(c + " takes " + std::to_string(n) + " argument(s)"); };
    if (c == "--help" || c == "-h") { std::cout << kUsage; return 0; }
    if (c == "--status") { want(0); return status(); }
    if (c == "--boot") { want(1); return boot({a[1]}, false, dry); }
    if (c == "--boot-all") { want(0); return boot({"linux", "win11"}, true, dry); }
    if (c == "--benchmark-jit") { want(0); return benchmark(); }
    if (c == "--hotkeys") { want(1); return hotkeys(a[1]); }
    if (c == "--snapshot" || c == "--restore") {
        want(2);
        auto in = read_file(a[1]);
        auto out = c == "--snapshot" ? IgdcSnapshotCompressor::compress_snapshot(in) : IgdcSnapshotCompressor::decompress_snapshot(in);
        write_file(a[2], out);
        std::cout << in.size() << " -> " << out.size() << " bytes\n";
        return 0;
    }
    std::cerr << "unknown command " << c << '\n' << kUsage;
    return 2;
}
} // namespace

int main(int argc, char** argv) {
    try { return run(argc, argv); }
    catch (const std::exception& e) { std::cerr << "omnibusd: " << e.what() << '\n'; return 1; }
}
