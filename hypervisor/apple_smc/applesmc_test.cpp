#include "virtual_applesmc.hpp"
#include <cassert>
#include <iostream>

int main() {
    using namespace omnibus::hypervisor;
    VirtualAppleSMC smc;
    assert(smc.read_key("OSK0")->size() == 32);
    assert(smc.generate_xnu_devicetree_overlay().find("apple,smc") != std::string::npos);
    std::cout << "[PASS] VirtualAppleSMC: XNU SMC keys and DeviceTree overlay verified.\n";
    return 0;
}
