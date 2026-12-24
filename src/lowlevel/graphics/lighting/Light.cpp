#include "Light.h"

namespace Kubik::LowLevel::Graphics
{
    void Light::setColor(const Maths::Vector3& color)
    {
        m_color = color;
    }

    const Maths::Vector3& Light::getColor() const
    {
        return m_color;
    }

    void Light::setIntensity(float intensity)
    {
        m_intensity = intensity;
    }

    float Light::getIntensity() const
    {
        return m_intensity;
    }

    void Light::setEnabled(bool enabled)
    {
        m_enabled = enabled;
    }

    bool Light::isEnabled() const
    {
        return m_enabled;
    }

    void Light::getRenderData(LightRenderData& data) const
    {
        data.color = m_color;
        data.intensity = m_intensity;
        data.enabled = m_enabled;
    }
}