#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <platform/export.h>

namespace Kubik::LowLevel::InputDevices {

class KUBIK_PLATFORM_LL IInputDevice
{
public:
    virtual ~IInputDevice() = default;

    virtual const std::string& scheme()                  const = 0;
    virtual const std::string& name()                    const = 0;
    virtual bool               canHandle(const std::string& scheme) const = 0;
    virtual bool               isConnected()             const { return true; }

    // Resolve a key/button name to an internal id (scancode, button index, etc.)
    // path = URI path segments after scheme (e.g. ["key","w"], ["button","left"])
    // outId is filled by the device — stays 0 if unresolved
    virtual void resolveId(const std::vector<std::string>& path,
                           uint32_t& outId) const = 0;

    // Read digital state (buttons, keys)
    virtual bool  readBool (const std::vector<std::string>& path,
                          uint32_t resolvedId) const = 0;

    // Read analog state (axes, deltas, scroll)
    virtual float readFloat(const std::vector<std::string>& path,
                            uint32_t resolvedId,
                            int      axisIndex) const = 0;

    // Advance internal frame state — called by InputSystem::tick()
    virtual void poll() = 0;
};

} // namespace Kubik::LowLevel::InputDevices