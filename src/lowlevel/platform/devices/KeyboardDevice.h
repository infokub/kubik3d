#pragma once

#include <array>
#include <string>
#include "IInputDevice.h"
#include "DeviceEvents.h"
#include <platform/export.h>

namespace Kubik::LowLevel::InputDevices {

class KUBIK_PLATFORM_LL KeyboardDevice final : public IInputDevice
{
public:
    explicit KeyboardDevice(int index = 0);

    const std::string& scheme()                                   const override;
    const std::string& name()                                     const override;
    bool               canHandle(const std::string& s)            const override;
    void               resolveId(const std::vector<std::string>& path,
                   uint32_t& outId)                 const override;
    bool               readBool(const std::vector<std::string>& path,
                  uint32_t resolvedId)              const override;
    float              readFloat(const std::vector<std::string>& path,
                    uint32_t resolvedId,
                    int axisIndex)                   const override;
    void               poll()                                           override;

    // Called by Win32RawInput after parsing WM_INPUT
    void onKeyEvent(const KeyEvent& e);

private:
    static constexpr int kScanCount = 512;
    static constexpr int kVkCount   = 256;

    std::array<bool, kScanCount> m_scanCurr{};
    std::array<bool, kScanCount> m_scanPrev{};
    std::array<bool, kVkCount>   m_vkCurr{};
    std::array<bool, kVkCount>   m_vkPrev{};

    std::string m_scheme;
    std::string m_name;
};

} // namespace Kubik::LowLevel::InputDevices