#pragma once

#include <entt/entt.hpp>

#include "Scene/Component/gceEditorSelectedEntityTag.h"

namespace gce
{
    namespace scene
    {
        namespace utils
        {
            inline entt::entity GetEditorSelectedEntity(entt::registry& registry)
            {
                return registry.view<EditorSelectedEntityTag>().front();
            }

            inline void RemoveAllEditorSelections(entt::registry& registry)
            {
                registry.clear<EditorSelectedEntityTag>();
            }

            template <typename T>
            inline void TryCopyComponent(entt::registry& registry, entt::entity from, entt::entity to)
            {
                if (registry.all_of<T>(from))
                {
                    registry.emplace_or_replace<T>(to, registry.get<T>(from));
                }
            }

            template <typename T>
            inline void TryCopyTag(entt::registry& registry, entt::entity from, entt::entity to)
            {
                if (registry.all_of<T>(from))
                {
                    registry.emplace_or_replace<T>(to);
                }
            }
        }  // namespace utils
    }      // namespace scene
}  // namespace gce
