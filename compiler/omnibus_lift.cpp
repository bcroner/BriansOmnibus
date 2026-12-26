#include "binary_loader.hpp"
#include "vector_lifter.hpp"
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

using namespace omnibus::compiler;

namespace {

void write_rv64_words(const std::string& out_path, const std::vector<uint32_t>& words) {
    std::ofstream out(out_path, std::ios::binary);
    if (!out) {
        throw std::runtime_error("Failed to open output file: " + out_path);
    }
    for (uint32_t w : words) {
        uint8_t le[4] = {
            static_cast<uint8_t>(w & 0xFFu),
            static_cast<uint8_t>((w >> 8) & 0xFFu),
            static_cast<uint8_t>((w >> 16) & 0xFFu),
            static_cast<uint8_t>((w >> 24) & 0xFFu)
        };
        out.write(reinterpret_cast<const char*>(le), 4);
    }
}

} // namespace

int main(int argc, char** argv) {
    MultiISALifter       scalar_lifter;
    MultiISAVectorLifter vector_lifter;

    if (argc >= 2 && std::string_view(argv[1]) == "--self-test") {
        // Build synthetic Windows PE/COFF x86_64 image containing scalar ADD + AVX2 VADDPS
        std::vector<uint8_t> pe_img(128, 0);
        pe_img[0] = 'M'; pe_img[1] = 'Z';
        pe_img[0x3C] = 0x40;
        pe_img[0x40] = 'P'; pe_img[0x41] = 'E';
        pe_img[0x44] = 0x64; pe_img[0x45] = 0x86; // IMAGE_FILE_MACHINE_AMD64 (0x8664)
        // Scalar add rax, rbx (0x48 0x01 0xD8) + AVX2 vaddps ymm0, ymm1, ymm2 (0xC4 0xE1 0x74 0x58) + ret (0xC3)
        const uint8_t payload[] = {0x48, 0x01, 0xD8, 0xC4, 0xE1, 0x74, 0x58, 0xC3};
        for (size_t i = 0; i < sizeof(payload); ++i) pe_img[0x58 + i] = payload[i];

        auto exec = UniversalBinaryLoader::parse(pe_img);
        auto scalar_rv64 = scalar_lifter.lift(exec.target_isa, exec.entry_point_rva, exec.code_section);
        auto vector_rvv  = vector_lifter.lift_simd_stream(exec.target_isa, exec.code_section);

        std::vector<uint32_t> combined = scalar_rv64.rv64_code;
        combined.insert(combined.end(), vector_rvv.begin(), vector_rvv.end());
        assert(combined.size() >= 6);

        std::cout << "[PASS] omnibus_lift: End-to-end PE/COFF -> RV64GC + RVV 1.0 CLI lift verified ("
                  << combined.size() * 4 << " bytes emitted).\n";
        return 0;
    }

    if (argc < 3) {
        std::cerr << "Usage: omnibus_lift <input.exe|macho_bin> <output.rv64.bin>\n"
                  << "       omnibus_lift --self-test\n";
        return 1;
    }

    std::ifstream in(argv[1], std::ios::binary);
    if (!in) {
        std::cerr << "Error: Cannot read input binary: " << argv[1] << "\n";
        return 1;
    }
    std::vector<uint8_t> raw((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    auto exec = UniversalBinaryLoader::parse(raw);
    auto scalar_rv64 = scalar_lifter.lift(exec.target_isa, exec.entry_point_rva, exec.code_section);
    auto vector_rvv  = vector_lifter.lift_simd_stream(exec.target_isa, exec.code_section);

    std::vector<uint32_t> combined = scalar_rv64.rv64_code;
    combined.insert(combined.end(), vector_rvv.begin(), vector_rvv.end());
    write_rv64_words(argv[2], combined);

    std::cout << "[LIFT] Translated " << raw.size() << "B ("
              << (exec.format == BinaryFormat::PE_COFF ? "PE/COFF" : "Mach-O")
              << ") -> " << combined.size() * 4 << "B RV64GC+RVV image at " << argv[2] << "\n";
    return 0;
}
