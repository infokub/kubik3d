#pragma once

#include <graphics/export.h>
#include <platform/Window.h>

namespace Kubik::LowLevel::Graphics
{
    class KUBIK_GRAPHICS_LL RenderContext
    {
    public:
        bool init(Platform::Window& window);
        void frame();
        void shutdown();

    private:
        bool m_initialized = false;
    };
}