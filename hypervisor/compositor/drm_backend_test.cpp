#include "drm_wayland_backend.hpp"
#include "check.hpp"
#include <iostream>

int main() {
    using namespace omnibus::hypervisor;
    DrmWaylandBackend backend(31, 42);
    backend.switcher().attach_virtio_gpu_dmabuf(GuestOS::LinuxHost, 10, 3840, 2160);
    backend.switcher().attach_virtio_gpu_dmabuf(GuestOS::Windows11, 11, 3840, 2160);
    backend.switcher().attach_virtio_gpu_dmabuf(GuestOS::MacOS,     12, 3840, 2160);

    backend.ingest_evdev_packet({0, 0, 0x01, kKeyLeftMeta, 1});
    bool consumed = backend.ingest_evdev_packet({0, 100, 0x01, kKeyTab, 1});
    CHECK(consumed && backend.commit_count() == 1 && backend.last_commit().fb_dmabuf_fd == 11);
    CHECK(!backend.last_commit().committed);                        // nothing is attached to show it
    int shown = -1;
    backend.set_sink([&](const DrmAtomicCommit& c) { shown = c.fb_dmabuf_fd; return true; });
#if defined(__linux__)
    int p[2];
    CHECK(::pipe(p) == 0);
    input_event ev[3]{};
    ev[0].type = ev[1].type = EV_KEY; ev[0].code = kKeyTab; ev[0].value = 0; ev[1].code = kKeyTab; ev[1].value = 1; ev[2].type = EV_SYN;
    CHECK(::write(p[1], ev, sizeof ev) == static_cast<ssize_t>(sizeof ev));
    ::close(p[1]);
    CHECK(backend.pump_evdev(p[0]) == 3 && backend.pump_evdev(p[0]) == 0);
    ::close(p[0]);
#else
    backend.ingest_evdev_packet({0, 200, 0x01, kKeyTab, 1});
#endif
    CHECK(shown == 12 && backend.last_commit().committed);          // Super still held: on to macOS

    std::cout << "[PASS] DrmWaylandBackend verified.\n";
    return 0;
}
