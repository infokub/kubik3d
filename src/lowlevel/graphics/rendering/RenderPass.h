#pragma once

#include <graphics/export.h>
#include <graphics/rendering/RenderPassContext.h>

namespace Kubik::LowLevel::Graphics
{
    struct Renderable;

    // Contrat commun des étapes de rendu.
    class KUBIK_GRAPHICS_LL RenderPass
    {
    public:
        virtual ~RenderPass() = default;

        virtual bool accepts(const Renderable& renderable) const = 0;
        virtual void execute(RenderPassContext& context) = 0;
    };
}