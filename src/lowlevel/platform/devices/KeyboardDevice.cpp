#include "KeyboardDevice.h"

// platformScancodeFromName / platformVkFromName are defined in
// platform/Win32/Win32KeyResolver.cpp — same DLL, no windows.h here.
uint32_t platformScancodeFromName(const std::string& name);
uint32_t platformVkFromName(const std::string& name);

namespace Kubik::LowLevel::InputDevices {

static const std::string kScheme = "keyboard";

KeyboardDevice::KeyboardDevice(int index)
    : m_scheme(kScheme)
    , m_name("Keyboard " + std::to_string(index))
{}

const std::string& KeyboardDevice::scheme() const { return m_scheme; }
const std::string& KeyboardDevice::name()   const { return m_name;   }

bool KeyboardDevice::canHandle(const std::string& s) const
{
    return s == kScheme;
}

void KeyboardDevice::onKeyEvent(const KeyEvent& e)
{
    uint32_t sc = e.scancode;
    if (e.extended) sc |= 0x100;
    if (sc < kScanCount)     m_scanCurr[sc]        = e.pressed;
    if (e.vkCode < kVkCount) m_vkCurr[e.vkCode]    = e.pressed;
}

void KeyboardDevice::poll()
{
    m_scanPrev = m_scanCurr;
    m_vkPrev   = m_vkCurr;
}

void KeyboardDevice::resolveId(const std::vector<std::string>& path,
                               uint32_t& outId) const
{
    if (path.size() < 2) return;
    if (path[0] == "key")    outId = platformScancodeFromName(path[1]);
    if (path[0] == "symbol") outId = platformVkFromName(path[1]);
}

bool KeyboardDevice::readBool(const std::vector<std::string>& path,
                              uint32_t resolvedId) const
{
    if (path.size() < 1) return false;
    if (path[0] == "key")
        return resolvedId < kScanCount && m_scanCurr[resolvedId];
    if (path[0] == "symbol")
        return resolvedId < kVkCount && m_vkCurr[resolvedId];
    return false;
}

float KeyboardDevice::readFloat(const std::vector<std::string>& path,
                                uint32_t resolvedId,
                                int /*axisIndex*/) const
{
    // Keyboard has no analog axes — delegate to bool cast
    return readBool(path, resolvedId) ? 1.f : 0.f;
}

} // namespace Kubik::LowLevel::InputDevices