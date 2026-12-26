#include "drm_wayland_backend.hpp"
#include <cassert>
#include <iostream>

int main() {
    using namespace omnibus::hypervisor;
    DrmWaylandBackend backend(31, 42);
    backend.switcher().attach_virtio_gpu_dmabuf(GuestOS::LinuxHost, 10, 3840, 2160);
    backend.switcher().attach_virtio_gpu_dmabuf(GuestOS::Windows11, 11, 3840, 2160);
    backend.switcher().attach_virtio_gpu_dmabuf(GuestOS::MacOS,     12, 3840, 2160);

    backend.ingest_evdev_packet({0, 0, 0x01, KEY_LEFTMETA, 1});
    bool consumed = backend.ingest_evdev_packet({0, 100, 0x01, KEY_TAB, 1});
    assert(consumed && backend.commit_count() == 1 && backend.last_commit().fb_dmabuf_fd == 11);

    std::cout << "[PASS] DrmWaylandBackend verified.\n";
    return 0;
}
