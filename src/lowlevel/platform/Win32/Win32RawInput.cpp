#include "Win32RawInput.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace Kubik::LowLevel::Platform {

bool Win32RawInput::init(const RawInputDesc& desc)
{
    HWND hWnd = static_cast<HWND>(desc.hwnd);

    RAWINPUTDEVICE rid[2] = {};
    rid[0].usUsagePage = 0x01;
    rid[0].usUsage     = 0x06; // keyboard
    rid[0].dwFlags     = (desc.suppressLegacyKeyboard ? RIDEV_NOLEGACY : 0) | RIDEV_DEVNOTIFY;
    rid[0].hwndTarget  = hWnd;

    rid[1].usUsagePage = 0x01;
    rid[1].usUsage     = 0x02; // mouse
    rid[1].dwFlags     = RIDEV_DEVNOTIFY;
    rid[1].hwndTarget  = hWnd;

    if (!RegisterRawInputDevices(rid, 2, sizeof(RAWINPUTDEVICE)))
        return false;

    m_keyboards.push_back(std::make_unique<Kubik::LowLevel::InputDevices::KeyboardDevice>(0));
    m_mice.push_back(std::make_unique<Kubik::LowLevel::InputDevices::MouseDevice>(0));
    return true;
}

void Win32RawInput::shutdown()
{
    m_keyboards.clear();
    m_mice.clear();
}

void Win32RawInput::onWmInput(void* lParam)
{
    UINT size = 0;
    GetRawInputData(static_cast<HRAWINPUT>(lParam),
                    RID_INPUT, nullptr, &size, sizeof(RAWINPUTHEADER));
    if (size == 0) return;

    std::vector<BYTE> buf(size);
    if (GetRawInputData(static_cast<HRAWINPUT>(lParam),
                        RID_INPUT, buf.data(), &size, sizeof(RAWINPUTHEADER)) != size)
        return;

    const RAWINPUT* raw = reinterpret_cast<const RAWINPUT*>(buf.data());

    if (raw->header.dwType == RIM_TYPEKEYBOARD && !m_keyboards.empty()) {
        const RAWKEYBOARD& kb = raw->data.keyboard;
        Kubik::LowLevel::InputDevices::KeyEvent e;
        e.scancode = kb.MakeCode;
        e.vkCode   = kb.VKey;
        e.extended = (kb.Flags & RI_KEY_E0) != 0;
        e.pressed  = !(kb.Flags & RI_KEY_BREAK);
        m_keyboards[0]->onKeyEvent(e);
    }
    else if (raw->header.dwType == RIM_TYPEMOUSE && !m_mice.empty()) {
        const RAWMOUSE& rm = raw->data.mouse;
        Kubik::LowLevel::InputDevices::MouseEvent e;

        if (!(rm.usFlags & MOUSE_MOVE_ABSOLUTE)) {
            e.rawDeltaX = rm.lLastX;
            e.rawDeltaY = rm.lLastY;
        }
        // TODO: handle MOUSE_MOVE_ABSOLUTE (tablet, KVM, RDP)

        if (rm.usButtonFlags & RI_MOUSE_WHEEL)
            e.scrollDelta = static_cast<int32_t>(static_cast<SHORT>(rm.usButtonData));

        if (rm.usButtonFlags & RI_MOUSE_LEFT_BUTTON_DOWN)   e.buttonDownMask |= (1 << 0);
        if (rm.usButtonFlags & RI_MOUSE_LEFT_BUTTON_UP)     e.buttonUpMask   |= (1 << 0);
        if (rm.usButtonFlags & RI_MOUSE_RIGHT_BUTTON_DOWN)  e.buttonDownMask |= (1 << 1);
        if (rm.usButtonFlags & RI_MOUSE_RIGHT_BUTTON_UP)    e.buttonUpMask   |= (1 << 1);
        if (rm.usButtonFlags & RI_MOUSE_MIDDLE_BUTTON_DOWN) e.buttonDownMask |= (1 << 2);
        if (rm.usButtonFlags & RI_MOUSE_MIDDLE_BUTTON_UP)   e.buttonUpMask   |= (1 << 2);
        if (rm.usButtonFlags & RI_MOUSE_BUTTON_4_DOWN)      e.buttonDownMask |= (1 << 3);
        if (rm.usButtonFlags & RI_MOUSE_BUTTON_4_UP)        e.buttonUpMask   |= (1 << 3);
        if (rm.usButtonFlags & RI_MOUSE_BUTTON_5_DOWN)      e.buttonDownMask |= (1 << 4);
        if (rm.usButtonFlags & RI_MOUSE_BUTTON_5_UP)        e.buttonUpMask   |= (1 << 4);

        m_mice[0]->onMouseEvent(e);
    }
}

void Win32RawInput::onWmDeviceChange(uint64_t wParam, void* lParam)
{
    if (!m_onDeviceChange) return;
    // TODO: query device name from lParam (HANDLE)
    bool connected = (wParam == GIDC_ARRIVAL);
    m_onDeviceChange(connected, "Unknown Device");
}

void Win32RawInput::setDeviceChangeCallback(DeviceChangeCallback cb)
{
    m_onDeviceChange = std::move(cb);
}

Kubik::LowLevel::InputDevices::KeyboardDevice* Win32RawInput::keyboard(int i) const
{
    return i < (int)m_keyboards.size() ? m_keyboards[i].get() : nullptr;
}

Kubik::LowLevel::InputDevices::MouseDevice* Win32RawInput::mouse(int i) const
{
    return i < (int)m_mice.size() ? m_mice[i].get() : nullptr;
}

} // namespace Kubik::LowLevel::Platform