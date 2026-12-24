#include <windows.h>

#include "Sandbox.h"
#include <platform/Win32/Win32Window.h>
#include <graphics/core/RenderContext.h>

static constexpr int WINDOW_WIDTH = 1280;
static constexpr int WINDOW_HEIGHT = 720;

int WINAPI wWinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ PWSTR, _In_ int)
{
    Kubik::LowLevel::Platform::Win32Window window;

    if (!window.init(
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        "KUBIK Engine 3 - Sandbox"))
    {
        return 1;
    }

    Kubik::LowLevel::Graphics::RenderContext graphics;

    if (!graphics.init(window))
        return 1;

    Sandbox sandbox;
    sandbox.Start(WINDOW_WIDTH, WINDOW_HEIGHT);

    while (window.isOpen())
    {
        window.pollEvents();

        if (!window.isOpen())
            break;

        sandbox.Update();

        graphics.frame();
    }

    sandbox.Stop();
    graphics.shutdown();

    return 0;
}