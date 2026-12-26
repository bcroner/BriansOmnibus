#include "igdc_vm_snapshot.hpp"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    using namespace omnibus::hypervisor;
    std::vector<uint8_t> guest_ram(16384, 0x00);
    guest_ram[12288] = 0xDE; guest_ram[12289] = 0xAD; guest_ram[16383] = 0xEF;

    auto compressed = IgdcSnapshotCompressor::compress_snapshot(guest_ram);
    assert(compressed.size() < 4200);
    assert(IgdcSnapshotCompressor::decompress_snapshot(compressed) == guest_ram);

    std::cout << "[PASS] IgdcSnapshotCompressor verified (" << guest_ram.size() << "B -> " << compressed.size() << "B).\n";
    return 0;
}
