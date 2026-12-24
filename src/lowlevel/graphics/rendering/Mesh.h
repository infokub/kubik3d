#pragma once

#include <cstdint>
#include <vector>

#include <graphics/export.h>
#include <graphics/rendering/Vertex.h>

namespace Kubik::LowLevel::Graphics
{
    struct KUBIK_GRAPHICS_LL Mesh
    {
        std::vector<Vertex> vertices;
        std::vector<uint32_t> triangles;

        void CalculateNormals();
    };
}