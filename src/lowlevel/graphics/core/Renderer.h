#pragma once

#include <memory>

#include <graphics/export.h>
#include <graphics/lighting/DirectionalLight.h>
#include <maths/Matrix4.h>

namespace Kubik::LowLevel::Graphics
{
    class Mesh;
    class MeshHandle;
    struct Renderable;
    class RenderableHandle;
    class View;
    class RenderPipeline;

    // Façade graphique utilisée par le développeur du jeu.
    //
    // Gère les ressources GPU, les soumissions et déclenche l'exécution de
    // la RenderPipeline pour une View. Ne réalise ni visibilité, ni
    // culling, ni tri (spec Pipeline §6.1, §8).
    class KUBIK_GRAPHICS_LL Renderer
    {
    public:
        Renderer();
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;
        Renderer(Renderer&&) = delete;
        Renderer& operator=(Renderer&&) = delete;

        MeshHandle createMesh(const Mesh& mesh);
        void destroyMesh(MeshHandle mesh);

        RenderableHandle submit(const Renderable& renderable);
        void submitLight(const DirectionalLight& light);

        void updateTransform(RenderableHandle handle, const Maths::Matrix4& transform);
        void remove(RenderableHandle handle);

        void render(const View& view);

        void clearSubmissions();
        void clearLights();

    private:
        struct Impl;
        std::unique_ptr<Impl> m_impl;
    };
}