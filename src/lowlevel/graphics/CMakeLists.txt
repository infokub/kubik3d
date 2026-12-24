cmake_minimum_required(VERSION 3.20)
project(Kubik.LowLevel.Graphics LANGUAGES CXX)

add_library(Kubik.LowLevel.Graphics SHARED
    export.h

    # Core
    core/RenderContext.h
    core/RenderContext.cpp
    core/ShaderProgram.h
    core/ShaderProgram.cpp
    core/Renderer.h
    core/Renderer.cpp
    core/RendererInternal.h
    core/RendererInternal.cpp

    # Rendering
    rendering/Camera.h
    rendering/View.h
    rendering/Vertex.h
    rendering/Renderable.h
    rendering/Renderable.cpp
    rendering/Mesh.h
    rendering/Mesh.cpp
    rendering/Material.h
    rendering/Material.cpp
    rendering/MaterialProperty.h
    rendering/RenderPassContext.h
    rendering/RenderPassContext.cpp
    rendering/RenderPass.h
    rendering/RenderPipeline.h
    rendering/RenderPipeline.cpp

    # Passes
    passes/OpaquePass.h
    passes/OpaquePass.cpp

    # Lighting
    lighting/Light.h
    lighting/Light.cpp
    lighting/DirectionalLight.h
    lighting/DirectionalLight.cpp
)

target_compile_features(Kubik.LowLevel.Graphics PUBLIC
    cxx_std_20
)

target_compile_definitions(Kubik.LowLevel.Graphics PRIVATE
    KUBIK_GRAPHICS_LL_EXPORTS
    WIN32_LEAN_AND_MEAN
)

target_include_directories(Kubik.LowLevel.Graphics PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../..
)

target_link_libraries(Kubik.LowLevel.Graphics
    PUBLIC
        Kubik.LowLevel.Platform
        Kubik.LowLevel.Maths
    PRIVATE
        bgfx
        bx
)
