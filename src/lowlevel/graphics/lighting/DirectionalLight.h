#pragma once

#include "Light.h"

namespace Kubik::LowLevel::Graphics
{
    /**
     * @brief Source lumineuse directionnelle.
     *
     * La direction représente le sens de propagation de la lumière.
     */
    class KUBIK_GRAPHICS_LL DirectionalLight : public Light
    {
    public:
        void setDirection(const Maths::Vector3& direction);
        const Maths::Vector3& getDirection() const;

        void getRenderData(LightRenderData& data) const override;

    private:
        Maths::Vector3 m_direction{ 0.0f, -1.0f, 0.0f };
    };
}