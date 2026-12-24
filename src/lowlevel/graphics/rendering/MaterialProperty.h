#pragma once

#include <maths/Vector2.h>
#include <maths/Vector3.h>

#include <variant>

namespace Kubik::LowLevel::Graphics
{
    struct Color
    {
        float r = 1.0f;
        float g = 1.0f;
        float b = 1.0f;
        float a = 1.0f;
    };

    class MaterialProperty
    {
    public:
        using Value = std::variant<
            float,
            Maths::Vector2,
            Maths::Vector3,
            Color
        >;

        MaterialProperty() = default;

        MaterialProperty(float value)
            : m_value(value)
        {
        }

        MaterialProperty(const Maths::Vector2& value)
            : m_value(value)
        {
        }

        MaterialProperty(const Maths::Vector3& value)
            : m_value(value)
        {
        }

        MaterialProperty(const Color& value)
            : m_value(value)
        {
        }

        const Value& value() const
        {
            return m_value;
        }

        template<typename T>
        bool is() const
        {
            return std::holds_alternative<T>(m_value);
        }

        template<typename T>
        const T* getIf() const
        {
            return std::get_if<T>(&m_value);
        }

        template<typename T>
        T* getIf()
        {
            return std::get_if<T>(&m_value);
        }

        template<typename T>
        void set(T&& value)
        {
            m_value = std::forward<T>(value);
        }

    private:
        Value m_value = 0.0f;
    };
}