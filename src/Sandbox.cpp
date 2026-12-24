
#include "Sandbox.h"

#include <windows.h>

#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <chrono>
#include <cmath>

#include <maths/Vector3.h>
#include <maths/Matrix4.h>

namespace
{
    using namespace Kubik::LowLevel;

    void Log(const char* format, ...)
    {
        char buffer[1024];

        va_list args;
        va_start(args, format);
        std::vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);

        OutputDebugStringA(buffer);
        OutputDebugStringA("\n");
    }

    std::filesystem::path GetExecutableDirectory()
    {
        wchar_t path[MAX_PATH]{};

        const DWORD length = GetModuleFileNameW(nullptr, path, MAX_PATH);

        if (length == 0 || length >= MAX_PATH)
            return {};

        return std::filesystem::path(path).parent_path();
    }

    constexpr Maths::Vector3 CUBE_FACE_POSITIONS[6][4] =
    {
        // Front
        {
            {-1.f, -1.f,  1.f},
            { 1.f, -1.f,  1.f},
            { 1.f,  1.f,  1.f},
            {-1.f,  1.f,  1.f}
        },

        // Back
        {
            { 1.f, -1.f, -1.f},
            {-1.f, -1.f, -1.f},
            {-1.f,  1.f, -1.f},
            { 1.f,  1.f, -1.f}
        },

        // Left
        {
            {-1.f, -1.f, -1.f},
            {-1.f, -1.f,  1.f},
            {-1.f,  1.f,  1.f},
            {-1.f,  1.f, -1.f}
        },

        // Right
        {
            { 1.f, -1.f,  1.f},
            { 1.f, -1.f, -1.f},
            { 1.f,  1.f, -1.f},
            { 1.f,  1.f,  1.f}
        },

        // Top
        {
            {-1.f,  1.f,  1.f},
            { 1.f,  1.f,  1.f},
            { 1.f,  1.f, -1.f},
            {-1.f,  1.f, -1.f}
        },

        // Bottom
        {
            {-1.f, -1.f, -1.f},
            { 1.f, -1.f, -1.f},
            { 1.f, -1.f,  1.f},
            {-1.f, -1.f,  1.f}
        }
    };

    Graphics::Mesh BuildCubeMesh()
    {
        Graphics::Mesh mesh;

        mesh.vertices.reserve(24);
        mesh.triangles.reserve(36);

        for (const auto& face : CUBE_FACE_POSITIONS)
        {
            const uint32_t offset =
                static_cast<uint32_t>(mesh.vertices.size());

            for (const Maths::Vector3& position : face)
            {
                mesh.vertices.push_back({
                    position,
                    Maths::Vector3{}
                    });
            }

            mesh.triangles.insert(
                mesh.triangles.end(),
                {
                    offset, offset + 1, offset + 2,
                    offset, offset + 2, offset + 3
                }
            );
        }

        mesh.CalculateNormals();

        return mesh;
    }

    void SetTranslation(Maths::Matrix4& transform, float x, float y, float z)
    {
        float* matrix = transform.data();

        matrix[12] = x;
        matrix[13] = y;
        matrix[14] = z;
    }
}

void Sandbox::Start(uint16_t windowWidth, uint16_t windowHeight)
{
    Log("=== KUBIK Sandbox::Start ===");

    if (windowWidth == 0 || windowHeight == 0)
    {
        Log("[Graphics] ERROR: Invalid window dimensions.");
        return;
    }

    const std::filesystem::path executableDirectory =
        GetExecutableDirectory();

    if (executableDirectory.empty())
    {
        Log("[System] ERROR: Cannot resolve executable directory.");
        return;
    }

    Log("[System] Executable: %s",
        executableDirectory.string().c_str());

    const Graphics::Mesh cubeMesh = BuildCubeMesh();

    Log("[Mesh] Vertices: %zu", cubeMesh.vertices.size());
    Log("[Mesh] Triangles: %zu", cubeMesh.triangles.size() / 3);

    m_cubeMeshHandle = m_renderer.createMesh(cubeMesh);

    if (!m_cubeMeshHandle.isValid())
    {
        Log("[Graphics] ERROR: createMesh failed.");
        return;
    }

    Graphics::ShaderProgram::setShaderRoot(
        executableDirectory / "out"
    );

    m_shaderProgram = std::make_shared<Graphics::ShaderProgram>();

    if (!m_shaderProgram->load("defaultlit"))
    {
        Log("[Graphics] ERROR: ShaderProgram::load(\"basecolor\") failed.");
        Log("[Graphics] Expected shader: %s",
            (executableDirectory / "out" / "vulkan" /
                "vs_basecolor.bin").string().c_str());

        return;
    }

    // Matériau du premier cube : opaque.
    m_cubeMaterial = std::make_shared<Graphics::Material>(
        m_shaderProgram
    );

    m_cubeMaterial->setProperty(
        "u_color",
        Graphics::Color{ 0.2f, 0.65f, 1.0f, 1.0f }
    );

    m_cubeMaterial->setRenderQueue(Graphics::RenderQueue::Opaque);

    // Matériau du second cube : opaque.
    m_secondCubeMaterial = std::make_shared<Graphics::Material>(
        m_shaderProgram
    );

    m_secondCubeMaterial->setProperty(
        "u_color",
        Graphics::Color{ 1.0f, 0.35f, 0.15f, 1.0f }
    );

    m_secondCubeMaterial->setRenderQueue(Graphics::RenderQueue::Opaque);

    // Premier cube : animé.
    Graphics::Renderable cubeRenderable;

    cubeRenderable.mesh = m_cubeMeshHandle;
    cubeRenderable.material = m_cubeMaterial.get();
    cubeRenderable.transform = Maths::Matrix4::identity();

    SetTranslation(cubeRenderable.transform, -1.5f, 0.0f, 0.0f);

    m_cubeRenderableHandle = m_renderer.submit(cubeRenderable);

    if (!m_cubeRenderableHandle.isValid())
    {
        Log("[Graphics] ERROR: First Renderer::submit failed.");
        return;
    }

    // Second cube : statique.
    Graphics::Renderable secondCubeRenderable;

    secondCubeRenderable.mesh = m_cubeMeshHandle;
    secondCubeRenderable.material = m_secondCubeMaterial.get();
    secondCubeRenderable.transform = Maths::Matrix4::identity();

    SetTranslation(secondCubeRenderable.transform, 1.5f, 0.0f, 0.0f);

    m_secondCubeRenderableHandle = m_renderer.submit(secondCubeRenderable);

    if (!m_secondCubeRenderableHandle.isValid())
    {
        Log("[Graphics] ERROR: Second Renderer::submit failed.");
        return;
    }

    // Configuration de la caméra.
    const float aspect =
        static_cast<float>(windowWidth) /
        static_cast<float>(windowHeight);

    m_camera.view = Maths::Matrix4::lookAt(
        Maths::Vector3{ 0.0f, 0.0f, -5.0f },
        Maths::Vector3{ 0.0f, 0.0f,  0.0f },
        Maths::Vector3::up()
    );

    m_camera.projection = Maths::Matrix4::perspective(
        60.0f,
        aspect,
        0.1f,
        100.0f
    );

    m_view.camera = &m_camera;
    m_view.viewport = { 0, 0, windowWidth, windowHeight };

    // Configuration initiale de la lumière.
    m_directionalLight.setColor({ 1.0f, 1.0f, 1.0f });
    m_directionalLight.setIntensity(1.125f);
    m_directionalLight.setEnabled(true);

    m_startTime = std::chrono::steady_clock::now();

    Log("[Sandbox] Two cubes submitted.");
    Log("=== Sandbox initialized ===");
}

void Sandbox::Update()
{
    const float elapsed = std::chrono::duration<float>(
        std::chrono::steady_clock::now() - m_startTime
    ).count();

    // Animation du premier cube.
    Maths::Matrix4 rotation = Maths::Matrix4::rotationXY(
        elapsed * 0.6f,
        elapsed * 0.4f
    );

    SetTranslation(rotation, -1.5f, 0.0f, 0.0f);

    m_renderer.updateTransform(
        m_cubeRenderableHandle,
        rotation
    );

    // Rotation continue de la direction lumineuse autour de Y.
    constexpr float vertical = -0.35f;
    constexpr float horizontal = 0.9367497f;
    constexpr float rotationSpeed = 0.7f;

    const float angle = elapsed * rotationSpeed;

    m_directionalLight.setDirection({
        horizontal * std::cos(angle),
        vertical,
        horizontal * std::sin(angle)
        });

    // Intensité oscillant entre 0.25 et 2.0.
    m_directionalLight.setIntensity(
        1.125f + 0.875f * std::sin(elapsed * 1.3f)
    );

    m_renderer.submitLight(m_directionalLight);
    m_renderer.render(m_view);
}

void Sandbox::Stop()
{
    Log("[Sandbox] Stopping.");

    if (m_cubeRenderableHandle.isValid())
    {
        m_renderer.remove(m_cubeRenderableHandle);
        m_cubeRenderableHandle = {};
    }

    if (m_secondCubeRenderableHandle.isValid())
    {
        m_renderer.remove(m_secondCubeRenderableHandle);
        m_secondCubeRenderableHandle = {};
    }

    if (m_cubeMeshHandle.isValid())
    {
        m_renderer.destroyMesh(m_cubeMeshHandle);
        m_cubeMeshHandle = {};
    }

    m_cubeMaterial.reset();
    m_secondCubeMaterial.reset();
    m_shaderProgram.reset();

    Log("[Sandbox] Stopped.");
}
