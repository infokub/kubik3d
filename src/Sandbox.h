
#pragma once

#include <chrono>
#include <cstdint>
#include <memory>

#include <graphics/core/Renderer.h>
#include <graphics/core/ShaderProgram.h>
#include <graphics/lighting/DirectionalLight.h>

#include <graphics/rendering/Camera.h>
#include <graphics/rendering/Material.h>
#include <graphics/rendering/Mesh.h>
#include <graphics/rendering/Renderable.h>
#include <graphics/rendering/View.h>

namespace Graphics = Kubik::LowLevel::Graphics;

class Sandbox
{
public:
    void Start(uint16_t windowWidth, uint16_t windowHeight);
    void Update();
    void Stop();

private:
    // Le Renderer conserve une référence non propriétaire à cette lumière.
    Graphics::DirectionalLight m_directionalLight;

    Graphics::Renderer m_renderer;

    std::shared_ptr<Graphics::ShaderProgram> m_shaderProgram;
    std::shared_ptr<Graphics::Material> m_cubeMaterial;

    Graphics::MeshHandle m_cubeMeshHandle;
    Graphics::RenderableHandle m_cubeRenderableHandle;
    Graphics::RenderableHandle m_secondCubeRenderableHandle;
    std::shared_ptr<Graphics::Material> m_secondCubeMaterial;

    Graphics::Camera m_camera;
    Graphics::View m_view;

    std::chrono::steady_clock::time_point m_startTime;
};
