#include "binary_loader.hpp"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    using namespace omnibus::compiler;
    std::vector<uint8_t> pe_img(128, 0);
    pe_img[0] = 'M'; pe_img[1] = 'Z';
    pe_img[0x3C] = 0x40;
    pe_img[0x40] = 'P'; pe_img[0x41] = 'E';
    pe_img[0x44] = 0x64; pe_img[0x45] = 0xAA;
    auto loaded_pe = UniversalBinaryLoader::parse(pe_img);
    assert(loaded_pe.format == BinaryFormat::PE_COFF && loaded_pe.target_isa == SourceISA::ARM64);

    std::vector<uint8_t> macho_img(64, 0);
    macho_img[0] = 0xCF; macho_img[1] = 0xFA; macho_img[2] = 0xED; macho_img[3] = 0xFE;
    macho_img[4] = 0x0C; macho_img[7] = 0x01;
    auto loaded_macho = UniversalBinaryLoader::parse(macho_img);
    assert(loaded_macho.format == BinaryFormat::MACH_O && loaded_macho.target_isa == SourceISA::ARM64);

    std::cout << "[PASS] UniversalBinaryLoader: PE/COFF and Mach-O headers parsed.\n";
    return 0;
}
