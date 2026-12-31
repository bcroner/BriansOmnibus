#pragma once
#include "hotkey_daemon.hpp"
#include <cstdint>
#include <functional>
#include <utility>
#if defined(__linux__)
#include <cerrno>
#include <linux/input.h>
#include <unistd.h>
#endif

namespace omnibus::hypervisor {

struct RawEvdevPacket {
    uint64_t tv_sec;
    uint64_t tv_usec;
    uint16_t type;
    uint16_t code;
    int32_t  value;
};

struct DrmAtomicCommit {
    uint32_t crtc_id;
    uint32_t plane_id;
    int      fb_dmabuf_fd;
    uint32_t width;
    uint32_t height;
    bool     committed;          // a sink accepted it
};

// Puts a buffer on a display plane; returns whether it did. This repository has no DRM/KMS sink:
// without one attached, commits are recorded and `committed` stays false.
using PlaneSink = std::function<bool(const DrmAtomicCommit&)>;

class DrmWaylandBackend {
public:
    DrmWaylandBackend(uint32_t crtc_id, uint32_t primary_plane_id) noexcept
        : crtc_id_(crtc_id), plane_id_(primary_plane_id), daemon_(switcher_) {}

    OSTabSwitcher& switcher() noexcept { return switcher_; }
    [[nodiscard]] const OSTabSwitcher& switcher() const noexcept { return switcher_; }

    bool ingest_evdev_packet(const RawEvdevPacket& pkt) {
        if (pkt.type != 0x01 || pkt.value == 2) return false;
        GuestOS before = switcher_.current().os;
        bool consumed = daemon_.process_key_event({pkt.code, pkt.value == 1});
        if (consumed && before != switcher_.current().os) commit_active_plane();
        return consumed;
    }

    void set_sink(PlaneSink sink) { sink_ = std::move(sink); }

#if defined(__linux__)
    // Feeds every waiting event from /dev/input/event* to the hotkeys. Returns the number of events
    // read; 0 at end of file or when a non-blocking descriptor has nothing.
    size_t pump_evdev(int fd) {
        input_event ev[64];
        ssize_t n;
        do n = ::read(fd, ev, sizeof ev); while (n < 0 && errno == EINTR);
        size_t count = n > 0 ? static_cast<size_t>(n) / sizeof(input_event) : 0;
        for (size_t i = 0; i < count; ++i)
            ingest_evdev_packet({static_cast<uint64_t>(ev[i].input_event_sec), static_cast<uint64_t>(ev[i].input_event_usec), ev[i].type, ev[i].code, ev[i].value});
        return count;
    }
#endif

    DrmAtomicCommit commit_active_plane() {
        const auto& surf = switcher_.current();
        last_commit_ = {crtc_id_, plane_id_, surf.dmabuf_fd, surf.width, surf.height, false};
        last_commit_.committed = sink_ && surf.dmabuf_fd >= 0 && sink_(last_commit_);
        commit_count_++;
        return last_commit_;
    }

    [[nodiscard]] const DrmAtomicCommit& last_commit() const noexcept { return last_commit_; }
    [[nodiscard]] uint64_t commit_count() const noexcept { return commit_count_; }

private:
    uint32_t               crtc_id_;
    uint32_t               plane_id_;
    OSTabSwitcher          switcher_;
    CompositorHotkeyDaemon daemon_;
    DrmAtomicCommit        last_commit_{};
    uint64_t               commit_count_ = 0;
    PlaneSink              sink_;
};

} // namespace omnibus::hypervisor
