#include "MouseDevice.h"

namespace Kubik::LowLevel::InputDevices {

static const std::string kScheme = "mouse";

static uint32_t buttonIndexFromName(const std::string& name)
{
    if (name == "left")   return 0;
    if (name == "right")  return 1;
    if (name == "middle") return 2;
    if (name == "x1")     return 3;
    if (name == "x2")     return 4;
    return 0;
}

MouseDevice::MouseDevice(int index)
    : m_scheme(kScheme)
    , m_name("Mouse " + std::to_string(index))
{}

const std::string& MouseDevice::scheme() const { return m_scheme; }
const std::string& MouseDevice::name()   const { return m_name;   }

bool MouseDevice::canHandle(const std::string& s) const { return s == kScheme; }

void MouseDevice::onMouseEvent(const MouseEvent& e)
{
    m_rawDelta.x += static_cast<float>(e.rawDeltaX);
    m_rawDelta.y += static_cast<float>(e.rawDeltaY);
    m_position.x  = static_cast<float>(e.absX);
    m_position.y  = static_cast<float>(e.absY);
    m_scrollAcc  += e.scrollDelta;
    for (int i = 0; i < kButtonCount; ++i) {
        if (e.buttonDownMask & (1 << i)) m_btnCurr[i] = true;
        if (e.buttonUpMask   & (1 << i)) m_btnCurr[i] = false;
    }
}

void MouseDevice::poll()
{
    m_btnPrev   = m_btnCurr;
    m_rawDelta  = {};
    m_scrollAcc = 0;
}

void MouseDevice::resolveId(const std::vector<std::string>& path,
                            uint32_t& outId) const
{
    if (path.size() >= 2 && path[0] == "button")
        outId = buttonIndexFromName(path[1]);
    // delta/axis/scroll need no resolvedId — axisIndex drives readFloat directly
}

bool MouseDevice::readBool(const std::vector<std::string>& path,
                           uint32_t resolvedId) const
{
    if (!path.empty() && path[0] == "button") {
        int idx = static_cast<int>(resolvedId);
        return idx < kButtonCount && m_btnCurr[idx];
    }
    return false;
}

float MouseDevice::readFloat(const std::vector<std::string>& path,
                             uint32_t /*resolvedId*/,
                             int axisIndex) const
{
    if (path.empty()) return 0.f;
    if (path[0] == "delta")  return axisIndex == 0 ? m_rawDelta.x : m_rawDelta.y;
    if (path[0] == "axis")   return axisIndex == 0 ? m_position.x : m_position.y;
    if (path[0] == "scroll") return static_cast<float>(m_scrollAcc);
    return 0.f;
}

} // namespace Kubik::LowLevel::InputDevices