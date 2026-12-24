#pragma once

#include <cstdint>
#include <span>
#include <vector>

#include <graphics/export.h>
#include <graphics/lighting/Light.h>

namespace Kubik::LowLevel::Graphics
{
    class View;
    struct Renderable;
    struct GpuMesh;

    // Associe un Renderable à sa ressource GPU et à son programme shader,
    // déjà résolus par Renderer avant l'exécution de la pipeline. Les passes
    // ne résolvent jamais elles-mêmes un MeshHandle ou un ShaderProgram.
    struct RenderPassCandidate
    {
        const Renderable* renderable = nullptr;
        const GpuMesh* mesh = nullptr;

        // bgfx::ProgramHandle::idx du shader du Material, résolu par
        // Renderer (seul détenteur de l'accès ami à ShaderProgram).
        // Vaut UINT16_MAX si aucun programme valide n'a pu être résolu.
        uint16_t programIndex = UINT16_MAX;
    };

    // Données nécessaires à l'exécution d'une passe, et unique point
    // d'accès au dessin GPU exposé aux RenderPass : aucune passe ne doit
    // appeler BGFX directement, ni connaître GpuMesh ou ShaderProgram.
    class KUBIK_GRAPHICS_LL RenderPassContext
    {
    public:
        RenderPassContext(const View& view,
            std::span<const RenderPassCandidate> candidates,
            uint16_t viewId,
            const std::vector<const Light*>& lights)
            : m_view(view), m_candidates(candidates), m_viewId(viewId), m_lights(lights)
        {
        }

        const View& view() const { return m_view; }

        std::span<const RenderPassCandidate> candidates() const
        {
            return m_candidates;
        }

        uint16_t viewId() const { return m_viewId; }

        const std::vector<const Light*>& lights() const
        {
            return m_lights;
        }

        // Dessine un candidat résolu avec l'état de rendu par défaut
        // (écriture couleur+alpha+Z, test de profondeur).
        void draw(const RenderPassCandidate& candidate) const;

        // Dessine un candidat résolu avec un état de rendu explicite
        // (blending, culling...). Le type reste un uint64_t brut : sa
        // sémantique précise (bits BGFX_STATE_*) est un détail
        // d'implémentation, en attendant une abstraction RenderState
        // publique qui n'existe pas encore (pas anticipée prématurément).
        void draw(const RenderPassCandidate& candidate, uint64_t state) const;

    private:
        const View& m_view;
        std::span<const RenderPassCandidate> m_candidates;
        uint16_t m_viewId;
        const std::vector<const Light*>& m_lights;
    };
}