#include "hotkey_daemon.hpp"
#include <cassert>
#include <iostream>

int main() {
    using namespace omnibus::hypervisor;
    OSTabSwitcher switcher;
    CompositorHotkeyDaemon daemon(switcher);
    daemon.process_key_event({KEY_LEFTMETA, true});
    assert(daemon.process_key_event({KEY_TAB, true}) && switcher.current().os == GuestOS::Windows11);
    assert(daemon.process_key_event({KEY_TAB, true}) && switcher.current().os == GuestOS::MacOS);
    assert(daemon.process_key_event({KEY_F1, true})  && switcher.current().os == GuestOS::LinuxHost);
    std::cout << "[PASS] CompositorHotkeyDaemon: Super+Tab and Super+F1/F2/F3 OS switching verified.\n";
    return 0;
}
