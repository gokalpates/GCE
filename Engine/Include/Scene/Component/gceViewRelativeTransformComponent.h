#pragma once

#include <glm/glm.hpp>

namespace gce
{
    struct ViewRelativeTransformComponent
    {
            ViewRelativeTransformComponent() : m_ViewRelativeTransform(1.f)
            {
            }

            glm::mat4 m_ViewRelativeTransform;
    };
}  // namespace gce