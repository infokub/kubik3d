
#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

#include <graphics/export.h>
#include <graphics/lighting/Light.h>
#include <graphics/rendering/RenderPass.h>
#include <graphics/rendering/RenderPassContext.h>

namespace Kubik::LowLevel::Graphics
{
    class View;

    // Orchestre l'exécution ordonnée des passes de rendu.
    // Possède exclusivement ses passes : la copie est interdite.
    class KUBIK_GRAPHICS_LL RenderPipeline
    {
    public:
        RenderPipeline() = default;
        ~RenderPipeline() = default;

        RenderPipeline(const RenderPipeline&) = delete;
        RenderPipeline& operator=(const RenderPipeline&) = delete;

        RenderPipeline(RenderPipeline&&) noexcept = default;
        RenderPipeline& operator=(RenderPipeline&&) noexcept = default;

        void addPass(std::unique_ptr<RenderPass> pass);

        void setRenderSteps();

        void execute(
            const View& view,
            std::span<const RenderPassCandidate> candidates,
            uint16_t viewId,
            const std::vector<const Light*>& lights
        );

    private:
        std::vector<std::unique_ptr<RenderPass>> m_passes;
        std::vector<RenderPassCandidate> m_candidates;
    };
}
