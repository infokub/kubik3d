#include "RendererInternal.h"

namespace Kubik::LowLevel::Graphics
{
    Renderer::Impl::Impl()
    {
        // Le format GPU correspond exactement à Vertex : trois composantes
        // de position et trois de normale (cf. Vertex.h).
        vertexLayout
            .begin()
            .add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
            .add(bgfx::Attrib::Normal, 3, bgfx::AttribType::Float)
            .end();

        lightDirectionUniform = bgfx::createUniform("u_lightDirection", bgfx::UniformType::Vec4, 8);
        lightColorUniform = bgfx::createUniform("u_lightColor", bgfx::UniformType::Vec4, 8);
        lightParametersUniform = bgfx::createUniform("u_lightParameters", bgfx::UniformType::Vec4, 8);
        lightCountUniform = bgfx::createUniform("u_lightCount", bgfx::UniformType::Vec4);

        meshes.reserve(256);
        submissions.reserve(2048);
        submissionIndices.reserve(2048);
        candidatesScratch.reserve(2048);
        lights.reserve(8);

        // La composition de la pipeline standard (quelles passes, dans quel
        // ordre) est centralisée dans RenderPipeline::setRenderSteps() :
        // c'est la seule source de vérité, pour éviter deux endroits qui
        // décident indépendamment du contenu de la pipeline par défaut.
        pipeline.setRenderSteps();
    }
}