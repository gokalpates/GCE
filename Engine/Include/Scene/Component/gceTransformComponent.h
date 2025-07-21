#pragma once

#include <glm/glm.hpp>

namespace gce
{
    struct TransformComponent
    {
            TransformComponent()
                : m_LocalPosition(glm::vec3(0.f)),
                  m_LocalRotation(glm::vec3(0.f)),
                  m_LocalScale(glm::vec3(1.f)),
                  m_LocalTransform(glm::mat4(1.f)),
                  m_GlobalTransform(glm::mat4(1.f))
            {
            }

            TransformComponent(const glm::vec3& position, const glm::vec3& rotation, const glm::vec3& scale)
                : m_LocalPosition(position),
                  m_LocalRotation(rotation),
                  m_LocalScale(scale),
                  m_LocalTransform(glm::mat4(1.f)),
                  m_GlobalTransform(glm::mat4(1.f))
            {
            }

            glm::vec3 m_LocalPosition;
            glm::vec3 m_LocalRotation;
            glm::vec3 m_LocalScale;

            glm::mat4 m_LocalTransform;
            glm::mat4 m_GlobalTransform;
    };
}  // namespace gce