#pragma once

#include <cstdint>

#include <maths/Matrix4.h>

namespace Kubik::LowLevel::Graphics
{
    class Renderer;
    class RenderPipeline;
    class Material;

    class MeshHandle
    {
    public:
        MeshHandle() = default;

        bool isValid() const
        {
            return m_id != UINT32_MAX;
        }

    private:
        explicit MeshHandle(uint32_t id)
            : m_id(id)
        {
        }

        uint32_t m_id = UINT32_MAX;

        friend class Renderer;
        friend class RenderPipeline;
    };

    class RenderableHandle
    {
    public:
        RenderableHandle() = default;

        bool isValid() const
        {
            return m_id != UINT32_MAX;
        }

    private:
        explicit RenderableHandle(uint32_t id)
            : m_id(id)
        {
        }

        uint32_t m_id = UINT32_MAX;

        friend class Renderer;
    };

    struct Renderable
    {
        MeshHandle mesh;
        const Material* material = nullptr;
        Maths::Matrix4 transform = Maths::Matrix4::identity();

        bool applyMaterial() const;
    };
}