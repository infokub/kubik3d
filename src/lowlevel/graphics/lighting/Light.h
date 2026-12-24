#pragma once

#include <graphics/export.h>
#include <maths/Vector3.h>

namespace Kubik::LowLevel::Graphics
{
    /**
     * @brief Classe abstraite de base des sources lumineuses.
     *
     * Définit les propriétés communes aux différents types de lumière.
     */
    class KUBIK_GRAPHICS_LL Light
    {
    public:
        virtual ~Light() = default;

        // Couleur RGB de la lumière.
        void setColor(const Maths::Vector3& color);
        const Maths::Vector3& getColor() const;

        // Intensité lumineuse.
        void setIntensity(float intensity);
        float getIntensity() const;

        // Activation de la source lumineuse.
        void setEnabled(bool enabled);
        bool isEnabled() const;

    private:
        Maths::Vector3 m_color{ 1.0f, 1.0f, 1.0f };
        float m_intensity{ 1.0f };
        bool m_enabled{ true };
    };
}