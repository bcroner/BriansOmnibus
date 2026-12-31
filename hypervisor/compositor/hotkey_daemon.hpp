#pragma once
#include "os_tab_switcher.hpp"
#include <cstdint>

namespace omnibus::hypervisor {

// Linux input event codes (own names: <linux/input.h> defines KEY_* as macros)
constexpr uint16_t kKeyTab       = 15;
constexpr uint16_t kKeyF1        = 59;
constexpr uint16_t kKeyF2        = 60;
constexpr uint16_t kKeyF3        = 61;
constexpr uint16_t kKeyLeftMeta  = 125;
constexpr uint16_t kKeyRightMeta = 126;

struct InputKeyEvent {
    uint16_t keycode;
    bool     pressed;
};

class CompositorHotkeyDaemon {
public:
    explicit CompositorHotkeyDaemon(OSTabSwitcher& switcher) noexcept : switcher_(switcher) {}

    bool process_key_event(const InputKeyEvent& ev) noexcept {
        if (ev.keycode == kKeyLeftMeta || ev.keycode == kKeyRightMeta) {
            super_held_ = ev.pressed;
            return false;
        }
        if (super_held_ && ev.pressed) {
            if (ev.keycode == kKeyTab) { switcher_.cycle_next(); return true; }
            if (ev.keycode == kKeyF1)  { switcher_.switch_to(GuestOS::LinuxHost); return true; }
            if (ev.keycode == kKeyF2)  { switcher_.switch_to(GuestOS::Windows11); return true; }
            if (ev.keycode == kKeyF3)  { switcher_.switch_to(GuestOS::MacOS); return true; }
        }
        return false;
    }

private:
    OSTabSwitcher& switcher_;
    bool super_held_ = false;
};

} // namespace omnibus::hypervisor
