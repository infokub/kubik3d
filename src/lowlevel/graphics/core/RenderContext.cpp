#include "RenderContext.h"

#include <bgfx/bgfx.h>

namespace Kubik::LowLevel::Graphics
{
    bool RenderContext::init(Platform::Window& window)
    {
        bgfx::Init init{};
        init.type = bgfx::RendererType::Vulkan;
        init.swapChain.nwh = window.getNativeHandle();
        init.swapChain.width = window.width();
        init.swapChain.height = window.height();
        init.reset = BGFX_RESET_VSYNC;

        if (!bgfx::init(init))
            return false;

        m_initialized = true;

        bgfx::setViewClear(
            0,
            BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH,
            0x303040FF
        );

        bgfx::setViewRect(
            0,
            0,
            0,
            window.width(),
            window.height()
        );

        return true;
    }

    void RenderContext::frame()
    {
        if (!m_initialized)
            return;

        bgfx::touch(0);
        bgfx::frame();
    }

    void RenderContext::shutdown()
    {
        if (!m_initialized)
            return;

        bgfx::shutdown();
        m_initialized = false;
    }
}