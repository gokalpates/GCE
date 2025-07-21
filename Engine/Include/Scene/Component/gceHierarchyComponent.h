#pragma once

#include <entt/entt.hpp>

namespace gce
{
    struct HierarchyComponent
    {
            HierarchyComponent() : m_Parent(entt::null), m_DepthLevel(0)
            {
            }

            HierarchyComponent(entt::entity parent, int32_t depthLevel) : m_Parent(parent), m_DepthLevel(depthLevel)
            {
            }

            entt::entity m_Parent;
            int32_t m_DepthLevel;
    };
}  // namespace gce