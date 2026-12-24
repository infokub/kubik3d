#pragma once

#include <array>
#include <string>
#include <cstdint>
#include "IInputDevice.h"
#include "DeviceEvents.h"
#include <platform/export.h>
#include <Vector2.h>

namespace Kubik::LowLevel::InputDevices {

class KUBIK_PLATFORM_LL MouseDevice final : public IInputDevice
{
public:
    explicit MouseDevice(int index = 0);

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
    void onMouseEvent(const MouseEvent& e);

private:
    static constexpr int kButtonCount = 5;

    std::array<bool, kButtonCount>  m_btnCurr{};
    std::array<bool, kButtonCount>  m_btnPrev{};
    Kubik::LowLevel::Maths::Vector2 m_rawDelta{};
    Kubik::LowLevel::Maths::Vector2 m_position{};
    int32_t                         m_scrollAcc = 0;

    std::string m_scheme;
    std::string m_name;
};

} // namespace Kubik::LowLevel::InputDevices