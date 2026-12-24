#pragma once

#include <memory>
#include <functional>
#include <string>
#include "../devices/KeyboardDevice.h"
#include "../devices/MouseDevice.h"
#include <platform/export.h>

namespace Kubik::LowLevel::Platform {

struct RawInputDesc
{
    void* hwnd                   = nullptr;
    bool  suppressLegacyKeyboard = false;
};

using DeviceChangeCallback = std::function<void(bool connected, const std::string& name)>;

class KUBIK_PLATFORM_LL Win32RawInput
{
public:
    Win32RawInput() = default;

    Win32RawInput(const Win32RawInput&) = delete;
    Win32RawInput& operator=(const Win32RawInput&) = delete;

    Win32RawInput(Win32RawInput&&) = default;
    Win32RawInput& operator=(Win32RawInput&&) = default;
    bool init(const RawInputDesc& desc);
    void shutdown();

    // Forward WM_INPUT lParam — call from Win32Window raw input callback
    void onWmInput(void* lParam);

    // Forward WM_INPUT_DEVICE_CHANGE — call from Win32Window device change callback
    void onWmDeviceChange(uint64_t wParam, void* lParam);

    void setDeviceChangeCallback(DeviceChangeCallback cb);

    // Device access — inject into InputSystem::registerDevice()
    Kubik::LowLevel::InputDevices::KeyboardDevice* keyboard(int index = 0) const;
    Kubik::LowLevel::InputDevices::MouseDevice*    mouse(int index = 0)    const;

private:
    std::vector<std::unique_ptr<Kubik::LowLevel::InputDevices::KeyboardDevice>> m_keyboards;
    std::vector<std::unique_ptr<Kubik::LowLevel::InputDevices::MouseDevice>>    m_mice;

    DeviceChangeCallback m_onDeviceChange;
};

} // namespace Kubik::LowLevel::Platform