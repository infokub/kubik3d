#pragma once

#include "Renderer.h"
#include <graphics/rendering/RenderPipeline.h>
#include <graphics/lighting/Light.h>

#include <bgfx/bgfx.h>

#include <cstdint>
#include <unordered_map>
#include <vector>

#include <graphics/rendering/Renderable.h>
#include <graphics/rendering/RenderPassContext.h>

namespace Kubik::LowLevel::Graphics
{
    /**
     * @brief Représentation GPU interne d'un Mesh.
     *
     * Possède les buffers de sommets et d'indices associés.
     * Leur destruction est assurée par destroy().
     */
    struct GpuMesh
    {
        bgfx::VertexBufferHandle vbh = BGFX_INVALID_HANDLE;
        bgfx::IndexBufferHandle ibh = BGFX_INVALID_HANDLE;

        bool isValid() const
        {
            return bgfx::isValid(vbh) && bgfx::isValid(ibh);
        }

        void destroy()
        {
            if (bgfx::isValid(vbh))
                bgfx::destroy(vbh);

            if (bgfx::isValid(ibh))
                bgfx::destroy(ibh);

            vbh = BGFX_INVALID_HANDLE;
            ibh = BGFX_INVALID_HANDLE;
        }
    };

    /**
     * @brief Implémentation privée du Renderer.
     *
     * Regroupe les ressources GPU, les soumissions, les identifiants
     * de vues et la pipeline. Cette structure reste inaccessible
     * depuis l'interface publique de Renderer.
     */
    struct Renderer::Impl
    {
        struct Submission
        {
            uint32_t id;
            Renderable renderable;
        };

        // Format des sommets utilisé lors de la création des buffers GPU.
        bgfx::VertexLayout vertexLayout{};

        // Uniforms utilisés par les shaders éclairés.
        bgfx::UniformHandle lightDirectionUniform = BGFX_INVALID_HANDLE;
        bgfx::UniformHandle lightColorUniform = BGFX_INVALID_HANDLE;
        bgfx::UniformHandle lightParametersUniform = BGFX_INVALID_HANDLE;
        bgfx::UniformHandle lightCountUniform = BGFX_INVALID_HANDLE;

        // Sources lumineuses polymorphiques soumises au Renderer.
        std::vector<const Light*> lights;

        // Ressources GPU indexées par leur identifiant interne.
        std::vector<GpuMesh> meshes;
        uint32_t nextMeshId = 0;

        // Renderables soumis et index permettant leur accès par handle
        // (swap-with-last : retrait en O(1) sans décaler les autres).
        std::vector<Submission> submissions;
        std::vector<uint32_t> submissionIndices;
        uint32_t nextRenderableId = 0;

        // Candidats résolus (Renderable + GpuMesh + programme shader),
        // reconstruits à chaque render() ; réutilisé entre les appels pour
        // éviter une réallocation par frame.
        std::vector<RenderPassCandidate> candidatesScratch;

        // Association entre les vues applicatives et les vues BGFX.
        std::unordered_map<const View*, bgfx::ViewId> viewIds;
        bgfx::ViewId nextViewId = 0;

        // Pipeline exécutant les passes dans leur ordre d'enregistrement.
        RenderPipeline pipeline;

        Impl();
    };
}