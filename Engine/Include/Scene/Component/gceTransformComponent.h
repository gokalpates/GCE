#pragma once

#include <glm/glm.hpp>

namespace gce
{
    struct TransformComponent
    {
            TransformComponent()
                : m_LocalPosition(glm::dvec3(0.0)),
                  m_LocalRotation(glm::dvec3(0.0)),
                  m_LocalScale(glm::dvec3(1.0)),
                  m_LocalTransform(glm::dmat4(1.0)),
                  m_GlobalTransform(glm::dmat4(1.0))
            {
            }

            TransformComponent(const glm::dvec3& position, const glm::dvec3& rotation, const glm::dvec3& scale)
                : m_LocalPosition(position),
                  m_LocalRotation(rotation),
                  m_LocalScale(scale),
                  m_LocalTransform(glm::dmat4(1.0)),
                  m_GlobalTransform(glm::dmat4(1.0))
            {
            }

            glm::dvec3 m_LocalPosition;
            glm::dvec3 m_LocalRotation;
            glm::dvec3 m_LocalScale;

            glm::dmat4 m_LocalTransform;
            glm::dmat4 m_GlobalTransform;
    };
}  // namespace gce