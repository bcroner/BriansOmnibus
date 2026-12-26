#pragma once
#include "omnibus_lifter.hpp"
#include <algorithm>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace omnibus::compiler {

enum class BinaryFormat : uint8_t { PE_COFF, MACH_O };

struct LoadedExecutable {
    BinaryFormat         format;
    SourceISA            target_isa;
    uint64_t             entry_point_rva;
    std::vector<uint8_t> code_section;
};

class UniversalBinaryLoader {
public:
    [[nodiscard]] static LoadedExecutable parse(std::span<const uint8_t> image) {
        if (image.size() >= 2 && image[0] == 'M' && image[1] == 'Z') {
            uint32_t pe_offset = read_u32_le(image, 0x3C);
            if (pe_offset + 24 > image.size() || read_u32_le(image, pe_offset) != 0x00004550u) {
                throw std::runtime_error("Invalid PE signature");
            }
            uint16_t machine = read_u16_le(image, pe_offset + 4);
            SourceISA isa = (machine == 0xAA64u) ? SourceISA::ARM64 : SourceISA::X86_64;
            size_t start = std::min<size_t>(pe_offset + 24, image.size());
            return {BinaryFormat::PE_COFF, isa, 0x1000, std::vector<uint8_t>(image.begin() + start, image.end())};
        }
        if (image.size() >= 32 && read_u32_le(image, 0) == 0xFEEDFACFu) {
            uint32_t cputype = read_u32_le(image, 4);
            SourceISA isa = (cputype == 0x0100000Cu) ? SourceISA::ARM64 : SourceISA::X86_64;
            return {BinaryFormat::MACH_O, isa, 0x1000, std::vector<uint8_t>(image.begin() + 32, image.end())};
        }
        throw std::runtime_error("Unsupported executable header");
    }

private:
    static uint16_t read_u16_le(std::span<const uint8_t> b, size_t o) {
        return static_cast<uint16_t>(b[o]) | (static_cast<uint16_t>(b[o + 1]) << 8);
    }
    static uint32_t read_u32_le(std::span<const uint8_t> b, size_t o) {
        return static_cast<uint32_t>(b[o]) | (static_cast<uint32_t>(b[o + 1]) << 8) |
               (static_cast<uint32_t>(b[o + 2]) << 16) | (static_cast<uint32_t>(b[o + 3]) << 24);
    }
};

} // namespace omnibus::compiler
