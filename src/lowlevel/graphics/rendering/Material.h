#pragma once

#include "../export.h"
#include "MaterialProperty.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <type_traits>

namespace Kubik::LowLevel::Graphics
{
    class ShaderProgram;

    /**
     * @brief Catégorie de rendu d'un matériau.
     */
    enum class RenderQueue
    {
        Background,
        Opaque,
        AlphaTest,
        Transparent,
        Overlay
    };

    class KUBIK_GRAPHICS_LL Material
    {
    public:
        explicit Material(std::shared_ptr<ShaderProgram> shader);
        ~Material();

        Material(const Material&) = delete;
        Material& operator=(const Material&) = delete;

        Material(Material&&) noexcept;
        Material& operator=(Material&&) noexcept;

        ShaderProgram* shader()
        {
            return m_shader.get();
        }

        const ShaderProgram* shader() const
        {
            return m_shader.get();
        }

        void setShader(std::shared_ptr<ShaderProgram> shader)
        {
            m_shader = std::move(shader);
        }

        RenderQueue renderQueue() const
        {
            return m_renderQueue;
        }

        void setRenderQueue(RenderQueue queue)
        {
            m_renderQueue = queue;
        }

        int sortingOrder() const
        {
            return m_sortingOrder;
        }

        void setSortingOrder(int order)
        {
            m_sortingOrder = order;
        }

        void setProperty(
            const std::string& name,
            const MaterialProperty& property)
        {
            m_properties.insert_or_assign(name, property);
        }

        template<typename T>
            requires (!std::is_same_v<std::remove_cvref_t<T>, MaterialProperty>)
        void setProperty(const std::string& name, T&& value)
        {
            setProperty(name, MaterialProperty(std::forward<T>(value)));
        }

        bool hasProperty(const std::string& name) const
        {
            return m_properties.contains(name);
        }

        const MaterialProperty* property(const std::string& name) const
        {
            const auto it = m_properties.find(name);
            return it != m_properties.end() ? &it->second : nullptr;
        }

        MaterialProperty* property(const std::string& name)
        {
            const auto it = m_properties.find(name);
            return it != m_properties.end() ? &it->second : nullptr;
        }

        void removeProperty(const std::string& name)
        {
            m_properties.erase(name);
        }

        void clearProperties()
        {
            m_properties.clear();
        }

        const std::unordered_map<std::string, MaterialProperty>& properties() const
        {
            return m_properties;
        }

        // Transmet les propriétés au contexte BGFX avant le submit.
        void applyProperties() const;

    private:
        struct Impl;

        std::shared_ptr<ShaderProgram> m_shader;
        std::unordered_map<std::string, MaterialProperty> m_properties;
        std::unique_ptr<Impl> m_impl;

        RenderQueue m_renderQueue = RenderQueue::Opaque;
        int m_sortingOrder = 0;
    };
}