#pragma once

#include <glm/glm.hpp>

namespace gce
{
    struct ViewRelativeTransformComponent
    {
            ViewRelativeTransformComponent() : m_ViewRelativeTransform(1.f)
            {
            }

            ViewRelativeTransformComponent(const glm::mat4& viewRelativeTransform)
                : m_ViewRelativeTransform(viewRelativeTransform)
            {
            }

            glm::mat4 m_ViewRelativeTransform;
    };
}  // namespace gce