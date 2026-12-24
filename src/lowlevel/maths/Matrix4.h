#pragma once

#include <maths/Vector3.h>

#include <array>
#include <cmath>

namespace Kubik::LowLevel::Maths
{
    struct Matrix4
    {
        std::array<float, 16> values{};

        static Matrix4 identity()
        {
            Matrix4 result;

            result.values[0] = 1.0f;
            result.values[5] = 1.0f;
            result.values[10] = 1.0f;
            result.values[15] = 1.0f;

            return result;
        }

        // Right-handed view matrix, column-major.
        static Matrix4 lookAt(
            const Vector3& eye,
            const Vector3& target,
            const Vector3& up)
        {
            const Vector3 forward = (target - eye).normalized();
            const Vector3 right = Vector3::cross(forward, up).normalized();
            const Vector3 actualUp = Vector3::cross(right, forward);

            Matrix4 result = identity();

            result.values[0] = right.x;
            result.values[1] = actualUp.x;
            result.values[2] = -forward.x;

            result.values[4] = right.y;
            result.values[5] = actualUp.y;
            result.values[6] = -forward.y;

            result.values[8] = right.z;
            result.values[9] = actualUp.z;
            result.values[10] = -forward.z;

            result.values[12] = -Vector3::dot(right, eye);
            result.values[13] = -Vector3::dot(actualUp, eye);
            result.values[14] = Vector3::dot(forward, eye);

            return result;
        }

        // Right-handed perspective projection, Vulkan depth range [0, 1].
        // FOV is expressed in degrees.
        static Matrix4 perspective(
            float fovYDegrees,
            float aspect,
            float nearPlane,
            float farPlane)
        {
            constexpr float PI = 3.14159265358979323846f;

            const float fovRadians = fovYDegrees * (PI / 180.0f);
            const float f = 1.0f / std::tan(fovRadians * 0.5f);

            Matrix4 result;

            result.values[0] = f / aspect;
            result.values[5] = f;
            result.values[10] = farPlane / (nearPlane - farPlane);
            result.values[11] = -1.0f;
            result.values[14] = (farPlane * nearPlane) / (nearPlane - farPlane);

            return result;
        }

        // Rotation around X, followed by rotation around Y.
        // Angles are expressed in radians.
        static Matrix4 rotationXY(float angleX, float angleY)
        {
            const float sx = std::sin(angleX);
            const float cx = std::cos(angleX);
            const float sy = std::sin(angleY);
            const float cy = std::cos(angleY);

            Matrix4 result = identity();

            result.values[0] = cy;
            result.values[2] = -sy;

            result.values[4] = sy * sx;
            result.values[5] = cx;
            result.values[6] = cy * sx;

            result.values[8] = sy * cx;
            result.values[9] = -sx;
            result.values[10] = cy * cx;

            return result;
        }

        const float* data() const
        {
            return values.data();
        }

        float* data()
        {
            return values.data();
        }
    };
}