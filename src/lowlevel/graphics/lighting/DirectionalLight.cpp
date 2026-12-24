#include "DirectionalLight.h"

namespace Kubik::LowLevel::Graphics
{
    void DirectionalLight::setDirection(const Maths::Vector3& direction)
    {
        m_direction = direction;
    }

    const Maths::Vector3& DirectionalLight::getDirection() const
    {
        return m_direction;
    }

    void DirectionalLight::getRenderData(LightRenderData& data) const
    {
        Light::getRenderData(data);
        data.direction = m_direction;
    }
}