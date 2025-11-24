#pragma once

#include <string>
#include <span>

#include <entt/entity/registry.hpp>

namespace gce
{
    class Scene
    {
        public:
            Scene();

            void SetName(const std::string& name);
            const std::string& GetName() const;
            entt::registry& GetRegistry();
            const entt::registry& GetRegistry() const;

            const std::span<const entt::entity> GetFirstDegreeChildren(entt::entity entity) const;
            void DFSTraverse(entt::entity entity, const std::function<void(entt::entity)>& functor);
            void SetEntityTransformDirty(entt::entity entity);

            bool IsHierarchyDirty() const;
            void RebuildHierarchy();

            entt::entity CreateEntity(const std::string& name);
            entt::entity CreateEntityFromSerializedID(entt::entity id);
            entt::entity DuplicateEntity(entt::entity entity);
            void SetParentEntity(entt::entity child, entt::entity parent);
            void DestroyEntity(entt::entity entity);
            void Clear();

        private:
            std::string m_Name;
            entt::registry m_Registry;

            bool m_IsHierarchyDirty;
            std::unordered_map<entt::entity, std::vector<entt::entity>> m_ParentToChildMap;
    };
}  // namespace gce
