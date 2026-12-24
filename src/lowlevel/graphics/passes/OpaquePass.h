#pragma once

#include <graphics/export.h>
#include <graphics/rendering/RenderPass.h>

namespace Kubik::LowLevel::Graphics
{
    struct Renderable;

    // Passe de rendu des géométries opaques.
    class KUBIK_GRAPHICS_LL OpaquePass final : public RenderPass
    {
    public:
        bool accepts(const Renderable& renderable) const override;

        void execute(RenderPassContext& context) override;
    };
}