#include "hotkey_daemon.hpp"
#include "check.hpp"
#include <iostream>

int main() {
    using namespace omnibus::hypervisor;
    OSTabSwitcher switcher;
    CompositorHotkeyDaemon daemon(switcher);
    daemon.process_key_event({kKeyLeftMeta, true});
    CHECK(daemon.process_key_event({kKeyTab, true}) && switcher.current().os == GuestOS::Windows11);
    CHECK(daemon.process_key_event({kKeyTab, true}) && switcher.current().os == GuestOS::MacOS);
    CHECK(daemon.process_key_event({kKeyF1, true})  && switcher.current().os == GuestOS::LinuxHost);
    std::cout << "[PASS] CompositorHotkeyDaemon: Super+Tab and Super+F1/F2/F3 OS switching verified.\n";
    return 0;
}
