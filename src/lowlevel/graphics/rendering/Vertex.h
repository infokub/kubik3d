#pragma once

#include <maths/Vector3.h>

namespace Kubik::LowLevel::Graphics
{
    /**
     * @brief Données géométriques d'un sommet.
     */
    struct Vertex
    {
        Maths::Vector3 position;
        Maths::Vector3 normal;
    };
}