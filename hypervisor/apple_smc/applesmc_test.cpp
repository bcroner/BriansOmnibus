#include "virtual_applesmc.hpp"
#include "check.hpp"
#include <iostream>

int main() {
    using namespace omnibus::hypervisor;
    VirtualAppleSMC smc;
    CHECK(smc.read_key("OSK0")->size() == 32);
    CHECK(smc.generate_xnu_devicetree_overlay().find("apple,smc") != std::string::npos);
    std::cout << "[PASS] VirtualAppleSMC: XNU SMC keys and DeviceTree overlay verified.\n";
    return 0;
}
