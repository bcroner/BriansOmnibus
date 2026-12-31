#include "igdc_vm_snapshot.hpp"
#include "check.hpp"
#include <iostream>
#include <vector>

int main() {
    using namespace omnibus::hypervisor;
    std::vector<uint8_t> guest_ram(16384, 0x00);
    guest_ram[12288] = 0xDE; guest_ram[12289] = 0xAD; guest_ram[16383] = 0xEF;

    auto compressed = IgdcSnapshotCompressor::compress_snapshot(guest_ram);
    CHECK(compressed.size() < 4200);
    CHECK(IgdcSnapshotCompressor::decompress_snapshot(compressed) == guest_ram);

    auto rejects = [](std::vector<uint8_t> b) { try { (void)IgdcSnapshotCompressor::decompress_snapshot(b); } catch (const std::runtime_error&) { return true; } return false; };
    for (size_t n = 0; n < compressed.size(); n += 97) CHECK(rejects({compressed.begin(), compressed.begin() + static_cast<std::ptrdiff_t>(n)}));
    auto huge = compressed; huge[10] = 0xFF; CHECK(rejects(huge));  // a header claiming terabytes
    auto tag = compressed; tag[12] = 9; CHECK(rejects(tag));
    CHECK(IgdcSnapshotCompressor::decompress_snapshot(IgdcSnapshotCompressor::compress_snapshot({})).empty());

    std::cout << "[PASS] IgdcSnapshotCompressor verified (" << guest_ram.size() << "B -> " << compressed.size() << "B).\n";
    return 0;
}
