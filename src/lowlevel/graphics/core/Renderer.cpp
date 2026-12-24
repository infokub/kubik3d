#include "Renderer.h"
#include "RendererInternal.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <utility>

#include <bgfx/bgfx.h>

#include <graphics/core/ShaderProgram.h>
#include <graphics/lighting/Light.h>

#include <graphics/rendering/Material.h>
#include <graphics/rendering/Mesh.h>
#include <graphics/rendering/Renderable.h>
#include <graphics/rendering/Vertex.h>
#include <graphics/rendering/View.h>

namespace Kubik::LowLevel::Graphics
{
    namespace
    {
        constexpr uint32_t InvalidIndex =
            std::numeric_limits<uint32_t>::max();

        constexpr uint32_t MaxShaderLights = 8;

        // Format GPU correspondant aux attributs déclarés dans VertexLayout.
        struct PosNormalVertex
        {
            float px, py, pz;
            float nx, ny, nz;
        };
    }

    Renderer::Renderer()
        : m_impl(std::make_unique<Impl>())
    {
    }

    Renderer::~Renderer()
    {
        // Libère les ressources GPU encore détenues par le Renderer.
        for (GpuMesh& mesh : m_impl->meshes)
            mesh.destroy();

        if (bgfx::isValid(m_impl->lightDirectionUniform))
            bgfx::destroy(m_impl->lightDirectionUniform);

        if (bgfx::isValid(m_impl->lightColorUniform))
            bgfx::destroy(m_impl->lightColorUniform);

        if (bgfx::isValid(m_impl->lightParametersUniform))
            bgfx::destroy(m_impl->lightParametersUniform);

        if (bgfx::isValid(m_impl->lightCountUniform))
            bgfx::destroy(m_impl->lightCountUniform);
    }

    MeshHandle Renderer::createMesh(const Mesh& mesh)
    {
        if (mesh.vertices.empty() || mesh.triangles.empty())
            return MeshHandle{};

        // Les indices doivent décrire exclusivement des triangles.
        if (mesh.triangles.size() % 3 != 0)
            return MeshHandle{};

        if (mesh.vertices.size() >
            std::numeric_limits<uint32_t>::max())
        {
            return MeshHandle{};
        }

        // Vérifie que chaque indice référence un sommet existant.
        for (uint32_t index : mesh.triangles)
        {
            if (index >= mesh.vertices.size())
                return MeshHandle{};
        }

        constexpr size_t VertexStride = sizeof(PosNormalVertex);
        constexpr size_t IndexStride = sizeof(uint32_t);

        // Vérifie les tailles avant leur multiplication pour éviter
        // tout dépassement lors du calcul des allocations GPU.
        if (mesh.vertices.size() >
            std::numeric_limits<uint32_t>::max() / VertexStride ||
            mesh.triangles.size() >
            std::numeric_limits<uint32_t>::max() / IndexStride)
        {
            return MeshHandle{};
        }

        const size_t vertexBytes =
            mesh.vertices.size() * VertexStride;

        const size_t indexBytes =
            mesh.triangles.size() * IndexStride;

        const bgfx::Memory* vertexMemory =
            bgfx::alloc(static_cast<uint32_t>(vertexBytes));

        if (!vertexMemory)
            return MeshHandle{};

        // Convertit les sommets CPU dans le format attendu par BGFX.
        auto* destination =
            reinterpret_cast<PosNormalVertex*>(vertexMemory->data);

        for (size_t i = 0; i < mesh.vertices.size(); ++i)
        {
            const Vertex& source = mesh.vertices[i];

            destination[i] = {
                source.position.x,
                source.position.y,
                source.position.z,
                source.normal.x,
                source.normal.y,
                source.normal.z
            };
        }

        bgfx::VertexBufferHandle vbh =
            bgfx::createVertexBuffer(
                vertexMemory,
                m_impl->vertexLayout
            );

        if (!bgfx::isValid(vbh))
            return MeshHandle{};

        // BGFX copie les indices dans sa mémoire de commande.
        const bgfx::Memory* indexMemory = bgfx::copy(
            mesh.triangles.data(),
            static_cast<uint32_t>(indexBytes)
        );

        if (!indexMemory)
        {
            bgfx::destroy(vbh);
            return MeshHandle{};
        }

        bgfx::IndexBufferHandle ibh =
            bgfx::createIndexBuffer(
                indexMemory,
                BGFX_BUFFER_INDEX32
            );

        if (!bgfx::isValid(ibh))
        {
            bgfx::destroy(vbh);
            return MeshHandle{};
        }

        // Réserve InvalidIndex comme valeur sentinelle.
        if (m_impl->nextMeshId == InvalidIndex)
        {
            bgfx::destroy(vbh);
            bgfx::destroy(ibh);
            return MeshHandle{};
        }

        const uint32_t id = m_impl->nextMeshId++;

        if (m_impl->meshes.size() <= id)
            m_impl->meshes.resize(static_cast<size_t>(id) + 1);

        m_impl->meshes[id] = { vbh, ibh };

        return MeshHandle(id);
    }

    void Renderer::destroyMesh(MeshHandle mesh)
    {
        if (!mesh.isValid() || mesh.m_id >= m_impl->meshes.size())
            return;

        m_impl->meshes[mesh.m_id].destroy();
    }

    RenderableHandle Renderer::submit(const Renderable& renderable)
    {
        // Une soumission doit référencer un MeshHandle et un Material valides.
        if (!renderable.mesh.isValid() || !renderable.material)
            return RenderableHandle{};

        if (m_impl->nextRenderableId == InvalidIndex)
            return RenderableHandle{};

        if (m_impl->submissions.size() >= InvalidIndex)
            return RenderableHandle{};

        const uint32_t id = m_impl->nextRenderableId++;
        const uint32_t index =
            static_cast<uint32_t>(m_impl->submissions.size());

        // L'index permet de retrouver une soumission à partir de son handle.
        if (m_impl->submissionIndices.size() <= id)
        {
            m_impl->submissionIndices.resize(
                static_cast<size_t>(id) + 1,
                InvalidIndex
            );
        }

        m_impl->submissions.push_back({ id, renderable });
        m_impl->submissionIndices[id] = index;

        return RenderableHandle(id);
    }

    void Renderer::submitLight(const Light& light)
    {
        // Le Renderer conserve une référence non propriétaire vers la lumière.
        m_impl->lights.push_back(&light);
    }

    void Renderer::updateTransform(
        RenderableHandle handle,
        const Maths::Matrix4& transform)
    {
        if (!handle.isValid() ||
            handle.m_id >= m_impl->submissionIndices.size())
        {
            return;
        }

        const uint32_t index =
            m_impl->submissionIndices[handle.m_id];

        if (index == InvalidIndex ||
            index >= m_impl->submissions.size())
        {
            return;
        }

        Impl::Submission& submission = m_impl->submissions[index];

        // Vérifie que le handle correspond toujours à cette soumission.
        if (submission.id != handle.m_id)
            return;

        submission.renderable.transform = transform;
    }

    void Renderer::remove(RenderableHandle handle)
    {
        if (!handle.isValid() ||
            handle.m_id >= m_impl->submissionIndices.size())
        {
            return;
        }

        const uint32_t index =
            m_impl->submissionIndices[handle.m_id];

        if (index == InvalidIndex ||
            index >= m_impl->submissions.size())
        {
            return;
        }

        auto& submissions = m_impl->submissions;

        const uint32_t lastIndex =
            static_cast<uint32_t>(submissions.size() - 1);

        if (submissions[index].id != handle.m_id)
            return;

        // Remplace l'élément supprimé par le dernier pour éviter
        // le déplacement de toutes les soumissions suivantes.
        if (index != lastIndex)
        {
            submissions[index] = std::move(submissions[lastIndex]);

            m_impl->submissionIndices[
                submissions[index].id
            ] = index;
        }

        submissions.pop_back();
        m_impl->submissionIndices[handle.m_id] = InvalidIndex;
    }

    void Renderer::render(const View& view)
    {
        // Chaque View applicative possède un identifiant BGFX stable.
        auto [it, inserted] = m_impl->viewIds.try_emplace(
            &view,
            m_impl->nextViewId
        );

        if (inserted)
            ++m_impl->nextViewId;

        const bgfx::ViewId viewId = it->second;

        if (view.viewport.width > 0 && view.viewport.height > 0)
        {
            bgfx::setViewRect(
                viewId,
                view.viewport.x,
                view.viewport.y,
                view.viewport.width,
                view.viewport.height
            );
        }

        // Configure les matrices de la View avant l'exécution des passes.
        if (view.camera != nullptr)
        {
            bgfx::setViewTransform(
                viewId,
                view.camera->view.data(),
                view.camera->projection.data()
            );
        }

        // Prépare les données des lumières pour les uniforms du shader.
        std::array<float, MaxShaderLights * 4> lightDirections{};
        std::array<float, MaxShaderLights * 4> lightColors{};
        std::array<float, MaxShaderLights * 4> lightParameters{};
        uint32_t lightCount = 0;

        for (const Light* light : m_impl->lights)
        {
            if (light == nullptr || lightCount >= MaxShaderLights)
                continue;

            LightRenderData data;
            light->getRenderData(data);

            if (!data.enabled)
                continue;

            const size_t offset =
                static_cast<size_t>(lightCount++) * 4;

            lightDirections[offset] = data.direction.x;
            lightDirections[offset + 1] = data.direction.y;
            lightDirections[offset + 2] = data.direction.z;

            lightColors[offset] = data.color.x;
            lightColors[offset + 1] = data.color.y;
            lightColors[offset + 2] = data.color.z;

            lightParameters[offset] = data.intensity;
        }

        const float countUniform[4] = {
            static_cast<float>(lightCount),
            0.0f,
            0.0f,
            0.0f
        };

        if (bgfx::isValid(m_impl->lightDirectionUniform))
        {
            bgfx::setUniform(
                m_impl->lightDirectionUniform,
                lightDirections.data(),
                MaxShaderLights
            );
        }

        if (bgfx::isValid(m_impl->lightColorUniform))
        {
            bgfx::setUniform(
                m_impl->lightColorUniform,
                lightColors.data(),
                MaxShaderLights
            );
        }

        if (bgfx::isValid(m_impl->lightParametersUniform))
        {
            bgfx::setUniform(
                m_impl->lightParametersUniform,
                lightParameters.data(),
                MaxShaderLights
            );
        }

        if (bgfx::isValid(m_impl->lightCountUniform))
            bgfx::setUniform(m_impl->lightCountUniform, countUniform);

        // Résout chaque soumission vers ses ressources GPU (mesh, programme
        // shader) avant de les transmettre à la pipeline. C'est le Renderer,
        // et lui seul, qui connaît BGFX et a l'accès ami à ShaderProgram :
        // les passes ne reçoivent que des candidats déjà résolus.
        auto& candidates = m_impl->candidatesScratch;
        candidates.clear();
        candidates.reserve(m_impl->submissions.size());

        for (const Impl::Submission& submission : m_impl->submissions)
        {
            const Renderable& renderable = submission.renderable;

            if (!renderable.mesh.isValid() ||
                renderable.mesh.m_id >= m_impl->meshes.size())
            {
                continue;
            }

            const GpuMesh& gpuMesh = m_impl->meshes[renderable.mesh.m_id];

            if (!gpuMesh.isValid())
                continue;

            uint16_t programIndex = std::numeric_limits<uint16_t>::max();

            if (renderable.material != nullptr)
            {
                if (const ShaderProgram* shader = renderable.material->shader();
                    shader != nullptr && shader->isValid())
                {
                    programIndex = shader->internalProgramIndex();
                }
            }

            candidates.push_back({ &renderable, &gpuMesh, programIndex });
        }

        // Le pipeline orchestre les passes ; chaque passe appelle
        // context.draw() sur les candidats qu'elle accepte.
        m_impl->pipeline.execute(
            view,
            { candidates.data(), candidates.size() },
            viewId,
            m_impl->lights
        );
    }

    void Renderer::clearSubmissions()
    {
        // Invalide les soumissions sans réinitialiser les identifiants.
        m_impl->submissions.clear();

        std::fill(
            m_impl->submissionIndices.begin(),
            m_impl->submissionIndices.end(),
            InvalidIndex
        );
    }

    void Renderer::clearLights()
    {
        m_impl->lights.clear();
    }
}