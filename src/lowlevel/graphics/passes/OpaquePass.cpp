#include "OpaquePass.h"

#include <algorithm>
#include <vector>

#include <graphics/rendering/Material.h>
#include <graphics/rendering/Renderable.h>
#include <graphics/rendering/RenderPassContext.h>

namespace Kubik::LowLevel::Graphics
{
    bool OpaquePass::accepts(const Renderable& renderable) const
    {
        return renderable.mesh.isValid()
            && renderable.material
            && renderable.material->renderQueue() == RenderQueue::Opaque;
    }

    void OpaquePass::execute(RenderPassContext& context)
    {
        const auto candidates = context.candidates();

        std::vector<const RenderPassCandidate*> sorted;
        sorted.reserve(candidates.size());

        for (const RenderPassCandidate& candidate : candidates)
            sorted.push_back(&candidate);

        // Opaque (spec §7.1) : le tri front-to-back demanderait la distance
        // à la caméra, que LowLevel ne calcule pas (visibilité = Runtime,
        // spec §8). sortingOrder reste le seul critère disponible ici.
        std::stable_sort(
            sorted.begin(),
            sorted.end(),
            [](const RenderPassCandidate* lhs, const RenderPassCandidate* rhs)
            {
                return lhs->renderable->material->sortingOrder()
                     < rhs->renderable->material->sortingOrder();
            }
        );

        for (const RenderPassCandidate* candidate : sorted)
            context.draw(*candidate);
    }
}
