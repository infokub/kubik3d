#include "Renderable.h"

#include "Material.h"
#include "../core/ShaderProgram.h"

namespace Kubik::LowLevel::Graphics
{
    bool Renderable::applyMaterial() const
    {
        if (!mesh.isValid() || !material)
            return false;

        const ShaderProgram* shader = material->shader();

        if (!shader || !shader->isValid())
            return false;

        material->applyProperties();

        return true;
    }
}