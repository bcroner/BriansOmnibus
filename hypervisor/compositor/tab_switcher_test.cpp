#include "os_tab_switcher.hpp"
#include <cassert>
#include <iostream>

int main() {
    using namespace omnibus::hypervisor;
    OSTabSwitcher switcher;
    switcher.attach_virtio_gpu_dmabuf(GuestOS::LinuxHost, 10, 3840, 2160);
    switcher.attach_virtio_gpu_dmabuf(GuestOS::Windows11, 11, 3840, 2160);
    switcher.attach_virtio_gpu_dmabuf(GuestOS::MacOS,     12, 3840, 2160);
    assert(switcher.cycle_next().os == GuestOS::Windows11);
    assert(switcher.cycle_next().os == GuestOS::MacOS);
    assert(switcher.cycle_next().os == GuestOS::LinuxHost);
    std::cout << "[PASS] OSTabSwitcher: Linux, Windows 11, and macOS DMA-BUF tabbing verified.\n";
    return 0;
}
