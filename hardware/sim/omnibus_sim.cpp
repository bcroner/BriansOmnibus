// Runs an RV64 ELF on the whole BriansOmnibus SoC RTL.
//   omnibus_sim prog.elf [--cycles N] [--latency N] [--seed N] [--trace] [--stats] [--expect TEXT]
// Exit status: 0 when the program writes "pass" to the test finisher, otherwise non-zero.
#include "Vomnibus_soc.h"
#include "verilated.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <memory>
#include <random>
#include <string>
#include <vector>

namespace {
constexpr uint64_t kRamBase = 0x80000000ull;
constexpr uint64_t kRamSize = 64ull << 20;
std::vector<uint8_t> ram(kRamSize, 0);

template <class T> T rd(const std::vector<uint8_t>& v, size_t o) {
    if (o + sizeof(T) > v.size()) { std::fprintf(stderr, "truncated ELF\n"); std::exit(2); }
    T t; std::memcpy(&t, &v[o], sizeof t); return t;
}

uint64_t load_elf(const char* path) {
    std::ifstream in(path, std::ios::binary);
    std::vector<uint8_t> f((std::istreambuf_iterator<char>(in)), {});
    if (f.size() < 64 || std::memcmp(f.data(), "\177ELF\2", 5) != 0 || rd<uint16_t>(f, 18) != 243) {
        std::fprintf(stderr, "%s: not an RV64 ELF file\n", path); std::exit(2);
    }
    uint64_t phoff = rd<uint64_t>(f, 32);
    uint16_t phsz = rd<uint16_t>(f, 54), phn = rd<uint16_t>(f, 56);
    for (unsigned i = 0; i < phn; ++i) {
        size_t p = phoff + size_t(i) * phsz;
        if (rd<uint32_t>(f, p) != 1) continue;
        uint64_t off = rd<uint64_t>(f, p + 8), pa = rd<uint64_t>(f, p + 24);
        uint64_t fsz = rd<uint64_t>(f, p + 32), msz = rd<uint64_t>(f, p + 40);
        if (msz == 0) continue;
        if (pa < kRamBase || pa - kRamBase + msz > kRamSize || off + fsz > f.size()) {
            std::fprintf(stderr, "segment at 0x%llx does not fit RAM\n", (unsigned long long)pa); std::exit(2);
        }
        if (fsz) std::memcpy(&ram[pa - kRamBase], &f[off], fsz);
    }
    return rd<uint64_t>(f, 24);
}
} // namespace

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    const char* elf = nullptr;
    std::string expect;
    uint64_t max_cycles = 20'000'000, latency = 2, seed = 0;
    bool trace = false, stats = false;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        auto num = [&] { return i + 1 < argc ? std::strtoull(argv[++i], nullptr, 0) : 0ull; };
        if (a == "--cycles") max_cycles = num();
        else if (a == "--latency") latency = num();
        else if (a == "--seed") seed = num();
        else if (a == "--trace") trace = true;
        else if (a == "--stats") stats = true;
        else if (a == "--expect" && i + 1 < argc) expect = argv[++i];
        else elf = argv[i];
    }
    if (!elf) { std::fprintf(stderr, "usage: omnibus_sim prog.elf [--cycles N] [--latency N] [--seed N] [--trace] [--stats] [--expect TEXT]\n"); return 2; }
    if (load_elf(elf) != kRamBase) { std::fprintf(stderr, "the entry point must be 0x80000000\n"); return 2; }

    auto dut = std::make_unique<Vomnibus_soc>();
    std::mt19937_64 rng(seed);
    std::string console;
    uint64_t retired[4] = {}, wait = 0;
    bool pending = false;

    dut->rst_n = 0; dut->clk = 0; dut->mem_ack = 0; dut->host_ack = 0; dut->uart_rx_valid = 0;
    for (int i = 0; i < 4; ++i) { dut->clk = !dut->clk; dut->eval(); }
    dut->clk = 0; dut->rst_n = 1; dut->eval();

    uint64_t cyc = 0;
    for (; cyc < max_cycles && !dut->finish_valid; ++cyc) {
        // RAM answers after a fixed (or, with --seed, random) number of cycles.
        dut->mem_ack = 0;
        if (dut->mem_req) {
            if (!pending) { pending = true; wait = seed ? rng() % (latency * 2 + 1) : latency; }
            if (wait == 0) {
                uint64_t off = dut->mem_addr - kRamBase;
                bool ok = dut->mem_addr >= kRamBase && off + 32 <= kRamSize;
                uint8_t line[32] = {};
                if (ok) std::memcpy(line, &ram[off], 32);
                if (dut->mem_we && ok) {
                    uint8_t w[32]; std::memcpy(w, dut->mem_wdata.data(), 32);
                    for (int b = 0; b < 32; ++b) if (dut->mem_wstrb >> b & 1) ram[off + b] = w[b];
                }
                std::memcpy(dut->mem_rdata.data(), line, 32);
                dut->mem_ack = 1; pending = false;
            } else --wait;
        }
        // Stand-in for the hypervisor side: the AppleSMC / VirtIO windows echo what was written.
        static uint64_t window[2][512];
        dut->host_ack = dut->host_req;
        if (dut->host_req) dut->host_rdata = window[dut->mmio_virtio_sel][dut->host_addr >> 3];
        dut->eval();
        if (dut->host_req && dut->host_we) window[dut->mmio_virtio_sel][dut->host_addr >> 3] = dut->host_wdata;

        dut->clk = 1; dut->eval();
        for (int h = 0; h < 4; ++h)
            if (dut->commit_valid >> h & 1) {
                ++retired[h];
                if (trace) {
                    uint64_t pc, val; std::memcpy(&pc, reinterpret_cast<char*>(dut->commit_pc.data()) + 8 * h, 8);
                    std::memcpy(&val, reinterpret_cast<char*>(dut->commit_data.data()) + 8 * h, 8);
                    std::fprintf(stderr, "%8llu h%d %010llx %08x", (unsigned long long)cyc, h, (unsigned long long)pc, dut->commit_inst[h]);
                    if (dut->commit_we >> h & 1) std::fprintf(stderr, " x%u=%016llx", unsigned(dut->commit_rd >> (5 * h) & 31), (unsigned long long)val);
                    std::fputc('\n', stderr);
                }
            }
        if (dut->uart_tx_valid) { console += char(dut->uart_tx_data); std::fputc(dut->uart_tx_data, stdout); std::fflush(stdout); }
        dut->clk = 0; dut->eval();
    }
    if (stats)
        std::fprintf(stderr, "[sim] %llu cycles, retired %llu/%llu/%llu/%llu\n", (unsigned long long)cyc,
                     (unsigned long long)retired[0], (unsigned long long)retired[1], (unsigned long long)retired[2], (unsigned long long)retired[3]);
    int rc = 0;
    if (!dut->finish_valid) { std::fprintf(stderr, "[FAIL] %s: no result after %llu cycles\n", elf, (unsigned long long)cyc); rc = 3; }
    else if ((dut->finish_code & 0xFFFF) != 0x5555) { std::fprintf(stderr, "[FAIL] %s: finisher code 0x%x (test %u)\n", elf, dut->finish_code, dut->finish_code >> 16); rc = 1; }
    else if (!expect.empty() && console.find(expect) == std::string::npos) { std::fprintf(stderr, "[FAIL] %s: console never printed \"%s\"\n", elf, expect.c_str()); rc = 4; }
    dut->final();
    return rc;
}
