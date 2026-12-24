
#include "RenderPipeline.h"

#include <utility>

#include <graphics/rendering/Renderable.h>
#include <graphics/rendering/View.h>
#include <graphics/passes/OpaquePass.h>

namespace Kubik::LowLevel::Graphics
{
    void RenderPipeline::addPass(std::unique_ptr<RenderPass> pass)
    {
        if (pass)
            m_passes.push_back(std::move(pass));
    }

    void RenderPipeline::setRenderSteps()
    {
        // Pipeline standard (spec §3.1) : Shadow, Opaque, Transparent.
        // Seul Opaque existe pour l'instant ; Shadow/Transparent seront
        // ajoutés ici quand leurs passes existeront, jamais ailleurs.
        m_passes.clear();
        addPass(std::make_unique<OpaquePass>());
    }

    void RenderPipeline::execute(
        const View& view,
        std::span<const RenderPassCandidate> candidates,
        uint16_t viewId,
        const std::vector<const Light*>& lights)
    {
        for (const auto& pass : m_passes)
        {
            m_candidates.clear();

            for (const RenderPassCandidate& candidate : candidates)
            {
                if (candidate.renderable && pass->accepts(*candidate.renderable))
                    m_candidates.push_back(candidate);
            }

            RenderPassContext context(
                view,
                { m_candidates.data(), m_candidates.size() },
                viewId,
                lights
            );

            pass->execute(context);
        }
    }
}
