#pragma once
#include <array>
#include <cstdint>
#include <stdexcept>
#include <string_view>

namespace omnibus::hypervisor {

enum class GuestOS : uint8_t { LinuxHost = 0, Windows11 = 1, MacOS = 2, Count = 3 };

struct GuestSurface {
    GuestOS          os;
    std::string_view label;
    int              dmabuf_fd;
    uint32_t         width;
    uint32_t         height;
    uint32_t         drm_fourcc;
    uint16_t         kvm_vmid;
    bool             active;
};

class OSTabSwitcher {
public:
    OSTabSwitcher() noexcept {
        surfaces_[0] = {GuestOS::LinuxHost, "Linux (RV64 Native)", -1, 3840, 2160, 0x34325258, 0, true};
        surfaces_[1] = {GuestOS::Windows11, "Windows 11 Pro",      -1, 3840, 2160, 0x34325258, 1, false};
        surfaces_[2] = {GuestOS::MacOS,     "macOS (XNU Guest)",   -1, 3840, 2160, 0x34325258, 2, false};
    }

    void attach_virtio_gpu_dmabuf(GuestOS os, int dmabuf_fd, uint32_t width, uint32_t height) {
        auto idx = static_cast<size_t>(os);
        if (idx >= surfaces_.size()) throw std::out_of_range("Invalid GuestOS");
        surfaces_[idx].dmabuf_fd = dmabuf_fd;
        surfaces_[idx].width     = width;
        surfaces_[idx].height    = height;
    }

    const GuestSurface& switch_to(GuestOS target) noexcept {
        const auto target_idx = static_cast<size_t>(target);
        for (size_t i = 0; i < surfaces_.size(); ++i) surfaces_[i].active = (i == target_idx);
        active_index_ = target_idx;
        return surfaces_[active_index_];
    }

    const GuestSurface& cycle_next() noexcept {
        return switch_to(static_cast<GuestOS>((active_index_ + 1) % surfaces_.size()));
    }

    [[nodiscard]] const GuestSurface& current() const noexcept { return surfaces_[active_index_]; }

private:
    std::array<GuestSurface, static_cast<size_t>(GuestOS::Count)> surfaces_{};
    size_t active_index_ = 0;
};

} // namespace omnibus::hypervisor
