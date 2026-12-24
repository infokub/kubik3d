#pragma once

#include "platform/Window.h"
#include <windows.h>

namespace Kubik::LowLevel::Platform
{
    class KUBIK_PLATFORM_LL Win32Window final : public Window
    {
    public:
        Win32Window() = default;
        ~Win32Window() override;

        Win32Window(const Win32Window&) = delete;
        Win32Window& operator=(const Win32Window&) = delete;

        bool init(int width, int height, const char* title) override;
        void pollEvents() override;

        bool isOpen() const override;
        void* getNativeHandle() const override;

        int width() const override;
        int height() const override;

    private:
        static LRESULT CALLBACK WindowProc(
            HWND hwnd,
            UINT message,
            WPARAM wParam,
            LPARAM lParam
        );

        HWND m_hwnd = nullptr;
        bool m_running = false;

        int m_width = 0;
        int m_height = 0;
    };
}