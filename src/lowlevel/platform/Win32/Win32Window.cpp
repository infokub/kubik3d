#include "Win32Window.h"

namespace Kubik::LowLevel::Platform
{
    namespace
    {
        constexpr const char* WINDOW_CLASS_NAME = "KubikWindow";
    }

    Win32Window::~Win32Window()
    {
        if (m_hwnd && IsWindow(m_hwnd))
            DestroyWindow(m_hwnd);

        m_hwnd = nullptr;
        m_running = false;
    }

    bool Win32Window::init(int width, int height, const char* title)
    {
        if (m_hwnd || width <= 0 || height <= 0 || !title)
            return false;

        HINSTANCE instance = GetModuleHandleA(nullptr);

        WNDCLASSEXA windowClass{};
        windowClass.cbSize = sizeof(WNDCLASSEXA);
        windowClass.lpfnWndProc = WindowProc;
        windowClass.hInstance = instance;
        windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
        windowClass.lpszClassName = WINDOW_CLASS_NAME;

        if (!RegisterClassExA(&windowClass))
        {
            if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
                return false;
        }

        RECT rect{ 0, 0, width, height };

        AdjustWindowRect(
            &rect,
            WS_OVERLAPPEDWINDOW,
            FALSE
        );

        m_hwnd = CreateWindowExA(
            0,
            WINDOW_CLASS_NAME,
            title,
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            rect.right - rect.left,
            rect.bottom - rect.top,
            nullptr,
            nullptr,
            instance,
            this
        );

        if (!m_hwnd)
            return false;

        RECT clientRect{};
        GetClientRect(m_hwnd, &clientRect);

        m_width = clientRect.right - clientRect.left;
        m_height = clientRect.bottom - clientRect.top;

        m_running = true;

        ShowWindow(m_hwnd, SW_SHOW);
        UpdateWindow(m_hwnd);

        return true;
    }

    void Win32Window::pollEvents()
    {
        MSG message{};

        while (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE))
        {
            if (message.message == WM_QUIT)
            {
                m_running = false;
                continue;
            }

            TranslateMessage(&message);
            DispatchMessageA(&message);
        }
    }

    bool Win32Window::isOpen() const
    {
        return m_running;
    }

    void* Win32Window::getNativeHandle() const
    {
        return m_hwnd;
    }

    int Win32Window::width() const
    {
        return m_width;
    }

    int Win32Window::height() const
    {
        return m_height;
    }

    LRESULT CALLBACK Win32Window::WindowProc(
        HWND hwnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam)
    {
        Win32Window* window = reinterpret_cast<Win32Window*>(
            GetWindowLongPtrA(hwnd, GWLP_USERDATA)
        );

        if (message == WM_NCCREATE)
        {
            auto* createStruct = reinterpret_cast<CREATESTRUCTA*>(lParam);

            window = static_cast<Win32Window*>(
                createStruct->lpCreateParams
            );

            SetWindowLongPtrA(
                hwnd,
                GWLP_USERDATA,
                reinterpret_cast<LONG_PTR>(window)
            );
        }

        switch (message)
        {
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            if (window)
            {
                window->m_running = false;
                window->m_hwnd = nullptr;
            }

            PostQuitMessage(0);
            return 0;

        case WM_SIZE:
            if (window)
            {
                window->m_width = LOWORD(lParam);
                window->m_height = HIWORD(lParam);
            }
            return 0;
        }

        return DefWindowProcA(hwnd, message, wParam, lParam);
    }
}