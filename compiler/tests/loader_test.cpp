// Loads the real executables built for the end-to-end tests, then feeds the loader damaged copies.
//   loader_test guest.dll guest.dylib
#include "binary_loader.hpp"
#include "check.hpp"
#include <fstream>
#include <iterator>
#include <random>

using namespace omnibus::compiler;

int main(int argc, char** argv) {
    for (const std::vector<uint8_t>& bad : {std::vector<uint8_t>{}, {'M', 'Z'}, {0xCF, 0xFA, 0xED, 0xFE}, {0x7F, 'E', 'L', 'F', 2, 1, 1, 0}}) {
        bool threw = false;
        try { (void)UniversalBinaryLoader::parse(bad); } catch (const std::runtime_error&) { threw = true; }
        CHECK(threw);
    }
    for (int i = 1; i < argc; ++i) {
        std::ifstream in(argv[i], std::ios::binary);
        const std::vector<uint8_t> f((std::istreambuf_iterator<char>(in)), {});
        CHECK(!f.empty());
        const auto x = UniversalBinaryLoader::parse(f);
        CHECK(x.format == (f[0] == 'M' ? BinaryFormat::PE_COFF : BinaryFormat::MACH_O));
        CHECK(x.target_isa == (f[0] == 'M' ? SourceISA::X86_64 : SourceISA::ARM64));
        CHECK(x.symbols.count("arith64") && x.symbols.count("fp_vec") && x.symbols.size() >= 50);
        for (auto& [n, a] : x.symbols) CHECK(a >= x.text_start && a < x.text_end);
        CHECK(x.code_pointers.size() >= 4);                                               // the ops[] table in guest.c
        // Moving the image moves every address by the same amount.
        const auto y = UniversalBinaryLoader::parse(f, x.load_address + 0x10000000);
        CHECK(y.symbols.at("arith64") == x.symbols.at("arith64") + 0x10000000 && y.code_pointers.size() == x.code_pointers.size());
        for (size_t k = 0; k < x.code_pointers.size(); ++k) CHECK(y.code_pointers[k] == x.code_pointers[k] + 0x10000000);

        std::mt19937 rng(7);
        for (int k = 0; k < 4000; ++k) {
            auto g = f;
            if (k % 4 == 0) g.resize(rng() % g.size());
            for (unsigned n = 1 + rng() % 6; n && !g.empty(); --n) g[rng() % std::min<size_t>(g.size(), 2048)] = static_cast<uint8_t>(rng());
            try { (void)UniversalBinaryLoader::parse(g); } catch (const std::runtime_error&) {}
        }
    }
    std::puts("[PASS] binary loader");
}
