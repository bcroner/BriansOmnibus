#include "omnibus_lifter.hpp"
#include <array>
#include <cassert>
#include <iostream>

int main() {
    using namespace omnibus::compiler;
    MultiISALifter lifter;
    constexpr std::array<uint8_t, 4> x86 = {0x48, 0x01, 0xD8, 0xC3};
    assert(lifter.lift(SourceISA::X86_64, 0x1000, x86).rv64_code.size() == 4);
    constexpr std::array<uint8_t, 8> arm = {0x00, 0x00, 0x01, 0xAB, 0xC0, 0x03, 0x5F, 0xD6};
    assert(lifter.lift(SourceISA::ARM64, 0x2000, arm).rv64_code.size() == 3);
    std::cout << "[PASS] MultiISALifter verified.\n";
    return 0;
}
