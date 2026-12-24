#pragma once

#include <cmath>

namespace Kubik::LowLevel::Maths {

struct Vector2
{
    float x = 0.f;
    float y = 0.f;

    Vector2() = default;
    constexpr Vector2(float x, float y) : x(x), y(y) {}

    Vector2  operator+(const Vector2& o) const { return {x + o.x, y + o.y}; }
    Vector2  operator-(const Vector2& o) const { return {x - o.x, y - o.y}; }
    Vector2  operator*(float s)          const { return {x * s,   y * s};   }
    Vector2& operator+=(const Vector2& o)      { x += o.x; y += o.y; return *this; }
    Vector2& operator*=(float s)               { x *= s;   y *= s;   return *this; }
    bool     operator==(const Vector2& o) const { return x == o.x && y == o.y; }
    bool     operator!=(const Vector2& o) const { return !(*this == o); }

    float length()    const { return std::sqrt(x*x + y*y); }
    Vector2 normalized() const {
        float l = length();
        return l > 1e-6f ? Vector2{x/l, y/l} : Vector2{};
    }

    static Vector2 zero()  { return {0.f, 0.f}; }
    static Vector2 one()   { return {1.f, 1.f}; }
};

} // namespace Kubik