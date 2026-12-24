#include "Material.h"
#include "../core/ShaderProgram.h"

#include <bgfx/bgfx.h>

#include <type_traits>
#include <variant>

namespace Kubik::LowLevel::Graphics
{
    struct Material::Impl
    {
        // Les handles sont conservés pour éviter de recréer les uniforms
        // à chaque rendu.
        std::unordered_map<std::string, bgfx::UniformHandle> uniforms;
    };

    Material::Material(std::shared_ptr<ShaderProgram> shader)
        : m_shader(std::move(shader)),
          m_impl(std::make_unique<Impl>())
    {
    }

    Material::~Material()
    {
        if (!m_impl)
            return;

        for (const auto& [name, handle] : m_impl->uniforms)
        {
            if (bgfx::isValid(handle))
                bgfx::destroy(handle);
        }
    }

    Material::Material(Material&&) noexcept = default;

    Material& Material::operator=(Material&&) noexcept = default;

    void Material::applyProperties() const
    {
        if (!m_shader || !m_shader->isValid() || !m_impl)
            return;

        for (const auto& [name, property] : m_properties)
        {
            auto it = m_impl->uniforms.find(name);

            if (it == m_impl->uniforms.end())
            {
                const bgfx::UniformHandle handle =
                    bgfx::createUniform(
                        name.c_str(),
                        bgfx::UniformType::Vec4
                    );

                if (!bgfx::isValid(handle))
                    continue;

                it = m_impl->uniforms.emplace(name, handle).first;
            }

            float values[4] = { 0.f, 0.f, 0.f, 1.f };

            std::visit(
                [&values](const auto& value)
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, float>)
                    {
                        values[0] = value;
                    }
                    else if constexpr (std::is_same_v<T, Maths::Vector2>)
                    {
                        values[0] = value.x;
                        values[1] = value.y;
                    }
                    else if constexpr (std::is_same_v<T, Maths::Vector3>)
                    {
                        values[0] = value.x;
                        values[1] = value.y;
                        values[2] = value.z;
                    }
                    else if constexpr (std::is_same_v<T, Color>)
                    {
                        values[0] = value.r;
                        values[1] = value.g;
                        values[2] = value.b;
                        values[3] = value.a;
                    }
                },
                property.value()
            );

            bgfx::setUniform(it->second, values);
        }
    }
}