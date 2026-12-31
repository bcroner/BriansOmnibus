#include "check.hpp"
#include "kvm_runner.hpp"
#include <array>
#include <cstdlib>
#include <string>

int main() {
    using namespace omnibus::compiler;
    using namespace omnibus::hypervisor;
    DynamicJITCache   jit;
    VirtualAppleSMC   smc;
    DrmWaylandBackend compositor(31, 42);
    KvmIoUringRunner  runner(jit, smc, compositor);

    constexpr std::array<uint8_t, 4> x86_code = {0x48, 0x01, 0xD8, 0xC3};
    (void)jit.lookup_or_translate(SourceISA::X86_64, 0x104020ULL, x86_code);
    KvmRunExit trap{KvmExitReason::OmnibusSmcIrq, 0x104020ULL, 0, 4, true};
    CHECK(runner.handle_vcpu_exit(trap) && runner.smc_evictions() == 1 && jit.size() == 0);
    KvmRunExit rd{KvmExitReason::Mmio, kAppleSmcBase, 0, 4, false};
    CHECK(runner.handle_vcpu_exit(rd) && rd.data == 0x02 && runner.applesmc_traps() == 1);
    KvmRunExit kick{KvmExitReason::Mmio, kVirtioBase + 0x10, 1, 4, true};
    CHECK(runner.handle_vcpu_exit(kick) && runner.virtio_traps() == 1 && compositor.commit_count() == 1);
    KvmRunExit other{KvmExitReason::Mmio, 0x40000000, 1, 4, true};
    CHECK(!runner.handle_vcpu_exit(other));

    // Real file I/O through the queue: 32 writes in flight, then read back.
    char path[] = "/tmp/omnibus_io_XXXXXX";
    int fd = ::mkstemp(path);
    CHECK(fd >= 0);
    ::unlink(path);
    auto& io = runner.io();
    std::array<std::array<uint8_t, 512>, 32> out{}, in{};
    for (size_t i = 0; i < 32; ++i) {
        out[i].fill(static_cast<uint8_t>(i * 7 + 1));
        io.submit({IoOp::Write, fd, i * 512, reinterpret_cast<uint64_t>(out[i].data()), 512, i});
    }
    uint64_t seen = 0;
    while (io.in_flight()) for (auto& c : io.reap(true)) { CHECK(c.res == 512); seen |= 1ull << c.user_data; }
    CHECK(seen == 0xFFFFFFFF);
    for (size_t i = 0; i < 32; ++i) io.submit({IoOp::Read, fd, i * 512, reinterpret_cast<uint64_t>(in[i].data()), 512, i});
    while (io.in_flight()) for (auto& c : io.reap(true)) CHECK(c.res == 512);
    CHECK(in == out);
    io.submit({IoOp::Read, -1, 0, reinterpret_cast<uint64_t>(in[0].data()), 512, 99});
    auto bad = io.reap(true);
    CHECK(bad.size() == 1 && bad[0].user_data == 99 && bad[0].res == -EBADF);
    ::close(fd);
    std::printf("[PASS] exit handling and file I/O (%s)\n", io.uses_kernel_ring() ? "io_uring" : "synchronous: io_uring is not available here");
}
