#pragma once

#include <maths/Matrix4.h>

namespace Kubik::LowLevel::Graphics
{
    struct Camera
    {
        Maths::Matrix4 view = Maths::Matrix4::identity();
        Maths::Matrix4 projection = Maths::Matrix4::identity();
    };
}