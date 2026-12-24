#pragma once

#include <cstdint>

namespace Kubik::LowLevel::InputDevices {

// Platform-agnostic key event — filled by platform layer (Win32RawInput etc.)
struct KeyEvent
{
    uint32_t scancode = 0;   // hardware scancode, layout-independent
    uint32_t vkCode   = 0;   // virtual key code, layout-dependent (symbol lookup)
    bool     pressed  = false;
    bool     extended = false; // distinguishes e.g. left/right modifier keys
};

// Platform-agnostic mouse event — filled by platform layer
struct MouseEvent
{
    int32_t rawDeltaX     = 0; // unaccelerated delta since last event
    int32_t rawDeltaY     = 0;
    int32_t absX          = 0; // absolute cursor position in client coords
    int32_t absY          = 0;
    int32_t scrollDelta   = 0; // wheel units (typically ±120)
    uint8_t buttonDownMask = 0; // bit per button: 0=left 1=right 2=middle 3=x1 4=x2
    uint8_t buttonUpMask   = 0;
};

} // namespace Kubik::LowLevel::InputDevices