#pragma once
#include "os_tab_switcher.hpp"
#include <cstdint>

namespace omnibus::hypervisor {

constexpr uint16_t KEY_TAB      = 15;
constexpr uint16_t KEY_F1       = 59;
constexpr uint16_t KEY_F2       = 60;
constexpr uint16_t KEY_F3       = 61;
constexpr uint16_t KEY_LEFTMETA = 125;

struct InputKeyEvent {
    uint16_t keycode;
    bool     pressed;
};

class CompositorHotkeyDaemon {
public:
    explicit CompositorHotkeyDaemon(OSTabSwitcher& switcher) noexcept : switcher_(switcher) {}

    bool process_key_event(const InputKeyEvent& ev) noexcept {
        if (ev.keycode == KEY_LEFTMETA) {
            super_held_ = ev.pressed;
            return false;
        }
        if (super_held_ && ev.pressed) {
            if (ev.keycode == KEY_TAB) { switcher_.cycle_next(); return true; }
            if (ev.keycode == KEY_F1)  { switcher_.switch_to(GuestOS::LinuxHost); return true; }
            if (ev.keycode == KEY_F2)  { switcher_.switch_to(GuestOS::Windows11); return true; }
            if (ev.keycode == KEY_F3)  { switcher_.switch_to(GuestOS::MacOS); return true; }
        }
        return false;
    }

private:
    OSTabSwitcher& switcher_;
    bool super_held_ = false;
};

} // namespace omnibus::hypervisor
