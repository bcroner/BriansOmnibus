#!/usr/bin/env bash
set -euo pipefail
mkdir -p compiler/lifter 
hypervisor/apple_smc 
hypervisor/edk2_riscv

==============================================================================


PART 1: C++20 PE/COFF (Windows) & Mach-O (macOS) Binary Loader


==============================================================================

cat << 'EOF' > compiler/lifter/binary_loader.hpp
#pragma once
#include "omnibus_lifter.hpp"
#include 
#include 
#include 
#include 
#include 
#include 
namespace omnibus::compiler {
enum class BinaryFormat : uint8_t {
PE_COFF, // Windows .exe / .dll / .sys
MACH_O   // macOS / XNU binaries
};
struct LoadedExecutable {
BinaryFormat         format;
SourceISA            target_isa;
uint64_t             entry_point_rva;
std::vector<uint8_t> code_section;
};
class UniversalBinaryLoader {
public:
[[nodiscard]] static LoadedExecutable parse(std::span image) {
if (image.size() >= 2 && image == 'M' && image == 'Z') {
return parse_pe_coff(image);
}
if (image.size() >= 4) {
uint32_t magic = read_u32_le(image, 0);
// MH_MAGIC_64 (0xFEEDFACF) or MH_CIGAM_64 (0xCFFAEDFE)
if (magic == 0xFEEDFACFu || magic == 0xCFFAEDFEu) {
return parse_mach_o(image);
}
}
throw std::runtime_error("Unsupported or truncated executable header (expected MZ/PE or Mach-O 64)");
}
private:
static uint16_t read_u16_le(std::span buf, size_t off) {
if (off + 2 > buf.size()) throw std::out_of_range("PE/Mach-O read_u16 out of bounds");
return static_cast<uint16_t>(buf[off]) | (static_cast<uint16_t>(buf[off + 1]) << 8);
}
static uint32_t read_u32_le(std::span<const uint8_t> buf, size_t off) {
if (off + 4 > buf.size()) throw std::out_of_range("PE/Mach-O read_u32 out of bounds");
return static_cast<uint32_t>(buf[off]) |
(static_cast<uint32_t>(buf[off + 1]) << 8) |
(static_cast<uint32_t>(buf[off + 2]) << 16) |
(static_cast<uint32_t>(buf[off + 3]) << 24);
}
static LoadedExecutable parse_pe_coff(std::span<const uint8_t> img) {
uint32_t pe_offset = read_u32_le(img, 0x3C);
if (pe_offset + 24 > img.size() || read_u32_le(img, pe_offset) != 0x00004550u) { // "PE\0\0"
throw std::runtime_error("Invalid PE signature");
}
uint16_t machine = read_u16_le(img, pe_offset + 4);
SourceISA isa = SourceISA::X86_64;
if (machine == 0x8664u) {        // IMAGE_FILE_MACHINE_AMD64
    isa = SourceISA::X86_64;
} else if (machine == 0xAA64u) { // IMAGE_FILE_MACHINE_ARM64
    isa = SourceISA::ARM64;
} else {
    throw std::runtime_error("Unsupported PE machine architecture");
}

uint32_t entry_rva = (pe_offset + 44 <= img.size()) ? read_u32_le(img, pe_offset + 40) : 0;
size_t code_start = std::min<size_t>(pe_offset + 24, img.size());
std::vector<uint8_t> code(img.begin() + code_start, img.end());

return LoadedExecutable{
    .format = BinaryFormat::PE_COFF,
    .target_isa = isa,
    .entry_point_rva = entry_rva,
    .code_section = std::move(code)
};
}
static LoadedExecutable parse_mach_o(std::span<const uint8_t> img) {
if (img.size() < 32) throw std::runtime_error("Truncated Mach-O 64 header");
uint32_t cputype = read_u32_le(img, 4);
SourceISA isa = SourceISA::ARM64;
if (cputype == 0x0100000Cu) {        // CPU_TYPE_ARM64
isa = SourceISA::ARM64;
} else if (cputype == 0x01000007u) { // CPU_TYPE_X86_64
isa = SourceISA::X86_64;
} else {
throw std::runtime_error("Unsupported Mach-O CPU type");
}
std::vector<uint8_t> code(img.begin() + 32, img.end());
return LoadedExecutable{
    .format = BinaryFormat::MACH_O,
    .target_isa = isa,
    .entry_point_rva = 0x1000,
    .code_section = std::move(code)
};
}
};
} // namespace omnibus::compiler
EOF
cat << 'EOF' > compiler/lifter/binary_loader_test.cpp
#include "binary_loader.hpp"
#include 
#include 
#include 
int main() {
using namespace omnibus::compiler;
// 1. Construct minimal synthetic Windows PE/COFF ARM64 executable image
std::vector<uint8_t> pe_img(128, 0);
pe_img[0] = 'M';
pe_img[1] = 'Z';
pe_img[0x3C] = 0x40; // e_lfanew = 0x40
pe_img[0x40] = 'P';
pe_img[0x41] = 'E';
pe_img[0x44] = 0x64; // IMAGE_FILE_MACHINE_ARM64 (0xAA64 little-endian)
pe_img[0x45] = 0xAA;
auto loaded_pe = UniversalBinaryLoader::parse(pe_img);
assert(loaded_pe.format == BinaryFormat::PE_COFF);
assert(loaded_pe.target_isa == SourceISA::ARM64);
// 2. Construct minimal synthetic macOS Mach-O 64 ARM64 binary
std::vector<uint8_t> macho_img(64, 0);
macho_img[0] = 0xCF;
macho_img[1] = 0xFA;
macho_img[2] = 0xED;
macho_img[3] = 0xFE; // MH_MAGIC_64
macho_img[4] = 0x0C;
macho_img[7] = 0x01; // CPU_TYPE_ARM64 (0x0100000C)
auto loaded_macho = UniversalBinaryLoader::parse(macho_img);
assert(loaded_macho.format == BinaryFormat::MACH_O);
assert(loaded_macho.target_isa == SourceISA::ARM64);
std::cout << "[PASS] UniversalBinaryLoader: Windows PE/COFF and macOS Mach-O headers parsed.\n";
return 0;
}
EOF
cat << 'EOF' > compiler/CMakeLists.txt
add_library(omnibus_lifter INTERFACE)
target_include_directories(omnibus_lifter INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/lifter)
add_executable(lifter_test lifter/lifter_test.cpp)
target_link_libraries(lifter_test PRIVATE omnibus_lifter)
target_compile_features(lifter_test PRIVATE cxx_std_20)
add_executable(binary_loader_test lifter/binary_loader_test.cpp)
target_link_libraries(binary_loader_test PRIVATE omnibus_lifter)
target_compile_features(binary_loader_test PRIVATE cxx_std_20)
EOF

==============================================================================


PART 2: Virtual AppleSMC & DeviceTree / ACPI Generator for XNU (macOS)


==============================================================================

cat << 'EOF' > hypervisor/apple_smc/virtual_applesmc.hpp
#pragma once
#include 
#include 
#include 
#include 
#include 
#include 
#include <unordered_map>
#include 
namespace omnibus::hypervisor {
class VirtualAppleSMC {
public:
VirtualAppleSMC() {
// Populate mandatory SMC keys queried by XNU during early boot
set_key("REV ", {0x02, 0x41, 0x0F, 0x00, 0x00, 0x97}); // SMC Firmware Revision
set_key("OSK0", {'o','u','r','h','a','r','d','w','o','r','k','b','y','t','h','e','s','e','w','o','r','d','s','g','u','a','r','d','e','d','p','l'});
set_key("OSK1", {'e','a','s','e','d','o','n','t','s','t','e','a','l','(','c',')','A','p','p','l','e','C','o','m','p','u','t','e','r','I','n','c'});
set_key("NATJ", {0x00}); // Ninja Action Timer
set_key("MSSP", {0x05}); // System power state S0
set_key("FNum", {0x02}); // 2 virtual fans
}
void set_key(const std::string& fourcc, std::vector<uint8_t> payload) {
if (fourcc.size() == 4) {
keys_[fourcc] = std::move(payload);
}
}
[[nodiscard]] std::optional<std::vector<uint8_t>> read_key(const std::string& fourcc) const {
auto it = keys_.find(fourcc);
if (it == keys_.end()) return std::nullopt;
return it->second;
}
// Generates DeviceTree overlay fragment exposing AppleSMC & virtio-gpu to XNU on Omnibus
[[nodiscard]] std::string generate_xnu_devicetree_overlay() const {
std::ostringstream dts;
dts << "/dts-v1/;\n"
<< "/ {\n"
<< "    compatible = "briansomnibus,rv64-xnu-bridge", "apple,arm-platform";\n"
<< "    #address-cells = <2>;\n"
<< "    #size-cells = <2>;\n\n"
<< "    smc@30000000 {\n"
<< "        compatible = "apple,smc", "briansomnibus,virtual-applesmc";\n"
<< "        reg = <0x0 0x30000000 0x0 0x1000>;\n"
<< "        key-count = <" << keys_.size() << ">;\n"
<< "    };\n\n"
<< "    virtio_gpu@30001000 {\n"
<< "        compatible = "virtio,mmio";\n"
<< "        reg = <0x0 0x30001000 0x0 0x200>;\n"
<< "        dmabuf-zero-copy = "enabled";\n"
<< "    };\n"
<< "};\n";
return dts.str();
}
private:
std::unordered_map<std::string, std::vector<uint8_t>> keys_;
};
} // namespace omnibus::hypervisor
EOF
cat << 'EOF' > hypervisor/apple_smc/applesmc_test.cpp
#include "virtual_applesmc.hpp"
#include 
#include 
int main() {
using namespace omnibus::hypervisor;
VirtualAppleSMC smc;
auto osk0 = smc.read_key("OSK0");
auto osk1 = smc.read_key("OSK1");
assert(osk0.has_value() && osk0->size() == 32);
assert(osk1.has_value() && osk1->size() == 32);
std::string dts = smc.generate_xnu_devicetree_overlay();
assert(dts.find("apple,smc") != std::string::npos);
assert(dts.find("dmabuf-zero-copy") != std::string::npos);
std::cout << "[PASS] VirtualAppleSMC: XNU SMC keys and DeviceTree overlay verified.\n";
return 0;
}
EOF

==============================================================================


PART 3: EDK II UEFI + swtpm (TPM 2.0) Windows 10 -> Windows 11 Pro Orchestrator


==============================================================================

cat << 'EOF' > hypervisor/edk2_riscv/launch_win11_guest.sh
#!/usr/bin/env bash
set -euo pipefail

BriansOmnibus Windows 10 -> Windows 11 Pro Guest Orchestrator