#pragma once
#include "hotkey_daemon.hpp"
#include <cstdint>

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
    bool     committed;
};

class DrmWaylandBackend {
public:
    DrmWaylandBackend(uint32_t crtc_id, uint32_t primary_plane_id) noexcept
        : crtc_id_(crtc_id), plane_id_(primary_plane_id), daemon_(switcher_) {}

    OSTabSwitcher& switcher() noexcept { return switcher_; }
    [[nodiscard]] const OSTabSwitcher& switcher() const noexcept { return switcher_; }

    bool ingest_evdev_packet(const RawEvdevPacket& pkt) noexcept {
        if (pkt.type != 0x01 || pkt.value == 2) return false;
        GuestOS before = switcher_.current().os;
        bool consumed = daemon_.process_key_event({pkt.code, pkt.value == 1});
        if (consumed && before != switcher_.current().os) commit_active_plane();
        return consumed;
    }

    DrmAtomicCommit commit_active_plane() noexcept {
        const auto& surf = switcher_.current();
        last_commit_ = {crtc_id_, plane_id_, surf.dmabuf_fd, surf.width, surf.height, true};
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
};

} // namespace omnibus::hypervisor
