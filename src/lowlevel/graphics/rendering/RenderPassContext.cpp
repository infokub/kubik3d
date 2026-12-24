#include "RenderPassContext.h"

#include <bgfx/bgfx.h>

#include <graphics/rendering/Renderable.h>
#include <graphics/core/RendererInternal.h>

namespace Kubik::LowLevel::Graphics
{
    void RenderPassContext::draw(const RenderPassCandidate& candidate) const
    {
        draw(candidate, BGFX_STATE_DEFAULT);
    }

    void RenderPassContext::draw(const RenderPassCandidate& candidate, uint64_t state) const
    {
        if (!candidate.renderable || !candidate.mesh || !candidate.mesh->isValid())
            return;

        if (candidate.programIndex == UINT16_MAX)
            return;

        // Transmet les propriétés du Material au shader (uniforms).
        if (!candidate.renderable->applyMaterial())
            return;

        const bgfx::ProgramHandle program{ candidate.programIndex };

        if (!bgfx::isValid(program))
            return;

        bgfx::setTransform(candidate.renderable->transform.data());
        bgfx::setVertexBuffer(0, candidate.mesh->vbh);
        bgfx::setIndexBuffer(candidate.mesh->ibh);
        bgfx::setState(state);
        bgfx::submit(m_viewId, program);
    }
}
