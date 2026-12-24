// Win32-specific implementation of key name → scancode / VK resolution.
// Sole file in platform/ that includes windows.h for key resolution.
// Functions declared in KeyboardDevice.cpp, defined here — same DLL.

#include <cstdint>
#include <unordered_map>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <string>

// TODO: extend — numpad, punctuation, PrintScreen, Pause, media keys
static const std::unordered_map<std::string, uint32_t>& vkTable()
{
    static const std::unordered_map<std::string, uint32_t> table = {
                                                                    {"space",     VK_SPACE},    {"enter",     VK_RETURN},
                                                                    {"escape",    VK_ESCAPE},   {"tab",       VK_TAB},
                                                                    {"backspace", VK_BACK},     {"delete",    VK_DELETE},
                                                                    {"insert",    VK_INSERT},   {"home",      VK_HOME},
                                                                    {"end",       VK_END},      {"pageup",    VK_PRIOR},
                                                                    {"pagedown",  VK_NEXT},     {"up",        VK_UP},
                                                                    {"down",      VK_DOWN},     {"left",      VK_LEFT},
                                                                    {"right",     VK_RIGHT},    {"lshift",    VK_LSHIFT},
                                                                    {"rshift",    VK_RSHIFT},   {"lctrl",     VK_LCONTROL},
                                                                    {"rctrl",     VK_RCONTROL}, {"lalt",      VK_LMENU},
                                                                    {"ralt",      VK_RMENU},
                                                                    {"f1", VK_F1},  {"f2",  VK_F2},  {"f3",  VK_F3},  {"f4",  VK_F4},
                                                                    {"f5", VK_F5},  {"f6",  VK_F6},  {"f7",  VK_F7},  {"f8",  VK_F8},
                                                                    {"f9", VK_F9},  {"f10", VK_F10}, {"f11", VK_F11}, {"f12", VK_F12},
                                                                    };
    return table;
}

uint32_t platformVkFromName(const std::string& name)
{
    if (name.size() == 1) {
        char c = static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
        if (c >= 'A' && c <= 'Z') return static_cast<uint32_t>(c);
        if (c >= '0' && c <= '9') return static_cast<uint32_t>(c);
    }
    auto it = vkTable().find(name);
    return it != vkTable().end() ? it->second : 0u;
}

uint32_t platformScancodeFromName(const std::string& name)
{
    uint32_t vk = platformVkFromName(name);
    if (vk == 0) return 0;
    // TODO: invalidate cache on WM_INPUTLANGCHANGE (layout change mid-session)
    return MapVirtualKeyEx(vk, MAPVK_VK_TO_VSC, GetKeyboardLayout(0));
}