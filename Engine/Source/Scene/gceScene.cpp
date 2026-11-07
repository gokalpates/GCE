#include "Scene/gceScene.h"

#include <stack>

#include "Scene/Component/gceIdentifierComponent.h"
#include "Scene/Component/gceHierarchyComponent.h"
#include "Scene/Component/gceTransformComponent.h"
#include "Scene/Component/gceViewRelativeTransformComponent.h"
#include "Scene/Component/gceLocalTransformDirtyTag.h"
#include "Scene/Component/gceMeshComponent.h"
#include "Scene/Component/gceMaterialComponent.h"
#include "Scene/Component/gceRendererComponent.h"

#include "Scene/gceSceneUtilities.h"

namespace gce
{
    Scene::Scene() : m_SceneName("Default Scene"), m_IsHierarchyDirty(false)
    {
    }

    void Scene::SetSceneName(const std::string& name)
    {
        m_SceneName = name;
    }

    const std::string& Scene::GetSceneName() const
    {
        return m_SceneName;
    }

    void Scene::SetSystemName(const std::optional<std::string>& name)
    {
        m_SystemName = name;
    }

    const std::optional<std::string>& Scene::GetSystemName() const
    {
        return m_SystemName;
    }

    entt::registry& Scene::GetRegistry()
    {
        return m_Registry;
    }

    const entt::registry& Scene::GetRegistry() const
    {
        return m_Registry;
    }

    const std::span<const entt::entity> Scene::GetFirstDegreeChildren(entt::entity entity) const
    {
        auto it = m_ParentToChildMap.find(entity);
        if (it == m_ParentToChildMap.end())
        {
            return {};
        }

        return it->second;
    }

    void Scene::DFSTraverse(entt::entity entity, const std::function<void(entt::entity)>& functor)
    {
        std::stack<entt::entity> stack;
        stack.push(entity);

        while (!stack.empty())
        {
            entt::entity current = stack.top();
            stack.pop();

            functor(current);

            auto childrenIterator = m_ParentToChildMap.find(current);
            if (childrenIterator != m_ParentToChildMap.end())
            {
                for (auto& child : childrenIterator->second)
                {
                    stack.push(child);
                }
            }
        }
    }

    void Scene::SetEntityTransformDirty(entt::entity entity)
    {
        m_Registry.emplace_or_replace<LocalTransformDirtyTag>(entity);
    }

    bool Scene::IsHierarchyDirty() const
    {
        return m_IsHierarchyDirty;
    }

    void Scene::RebuildHierarchy()
    {
        m_Registry.sort<HierarchyComponent>([](const HierarchyComponent& lhs, const HierarchyComponent& rhs)
                                            { return lhs.m_DepthLevel < rhs.m_DepthLevel; });

        m_ParentToChildMap.clear();

        auto view = m_Registry.view<HierarchyComponent>();
        for (auto& sceneEntity : view)
        {
            auto& hierarchyComponent = view.get<HierarchyComponent>(sceneEntity);
            if (hierarchyComponent.m_Parent != entt::null)
            {
                m_ParentToChildMap[hierarchyComponent.m_Parent].push_back(sceneEntity);
            }
        }

        m_IsHierarchyDirty = false;
    }

    entt::entity Scene::CreateEntity(const std::string& name)
    {
        auto entity = m_Registry.create();
        m_Registry.emplace<IdentifierComponent>(entity, name);
        m_Registry.emplace<HierarchyComponent>(entity);
        m_Registry.emplace<TransformComponent>(entity);
        m_Registry.emplace<ViewRelativeTransformComponent>(entity);

        SetEntityTransformDirty(entity);

        m_IsHierarchyDirty = true;

        return entity;
    }

    entt::entity Scene::CreateEntityFromSerializedID(entt::entity id)
    {
        auto entity = m_Registry.create(id);
        m_Registry.emplace<ViewRelativeTransformComponent>(entity);

        SetEntityTransformDirty(entity);

        m_IsHierarchyDirty = true;

        return entity;
    }

    entt::entity Scene::DuplicateEntity(entt::entity entity)
    {
        entt::entity duplicateRootEntity = entt::null;
        std::unordered_map<entt::entity, entt::entity> originalToDuplicate;

        DFSTraverse(entity,
                    [&](entt::entity originalEntity)
                    {
                        const auto& originalIdentifierComponent = m_Registry.get<IdentifierComponent>(originalEntity);
                        const auto& originalHierarchyComponent = m_Registry.get<HierarchyComponent>(originalEntity);

                        auto duplicateEntity = CreateEntity(originalIdentifierComponent.m_Name);
                        originalToDuplicate[originalEntity] = duplicateEntity;

                        auto& duplicateHierarchyComponent = m_Registry.get<HierarchyComponent>(duplicateEntity);

                        if (duplicateRootEntity == entt::null)
                        {
                            duplicateRootEntity = duplicateEntity;

                            duplicateHierarchyComponent = originalHierarchyComponent;
                        }
                        else
                        {
                            duplicateHierarchyComponent.m_Parent = originalToDuplicate[originalHierarchyComponent.m_Parent];
                            duplicateHierarchyComponent.m_DepthLevel = originalHierarchyComponent.m_DepthLevel;
                        }

                        scene::utils::TryCopyComponent<TransformComponent>(m_Registry, originalEntity, duplicateEntity);
                        scene::utils::TryCopyComponent<MeshComponent>(m_Registry, originalEntity, duplicateEntity);
                        scene::utils::TryCopyComponent<MaterialComponent>(m_Registry, originalEntity, duplicateEntity);
                        scene::utils::TryCopyComponent<RendererComponent>(m_Registry, originalEntity, duplicateEntity);
                    });

        return duplicateRootEntity;
    }

    void Scene::SetParentEntity(entt::entity child, entt::entity parent)
    {
        bool isParentDescendant = false;
        DFSTraverse(child,
                    [&](entt::entity entity)
                    {
                        if (entity == parent)
                        {
                            isParentDescendant = true;
                        }
                    });
        if (isParentDescendant)
        {
            return;
        }

        auto& childHierarchyComponent = m_Registry.get<HierarchyComponent>(child);

        int32_t deltaDepth = 0;

        if (parent == entt::null)
        {
            deltaDepth = -childHierarchyComponent.m_DepthLevel;
        }
        else
        {
            auto& parentHierarchyComponent = m_Registry.get<HierarchyComponent>(parent);

            deltaDepth = parentHierarchyComponent.m_DepthLevel + 1 - childHierarchyComponent.m_DepthLevel;
        }

        childHierarchyComponent.m_Parent = parent;

        DFSTraverse(child, [&](entt::entity entity) { m_Registry.get<HierarchyComponent>(entity).m_DepthLevel += deltaDepth; });

        SetEntityTransformDirty(child);

        m_IsHierarchyDirty = true;
    }

    void Scene::DestroyEntity(entt::entity entity)
    {
        std::vector<entt::entity> entitiesToDestroy;

        DFSTraverse(entity, [&](entt::entity entityToDestroy) { entitiesToDestroy.push_back(entityToDestroy); });

        for (auto it = entitiesToDestroy.rbegin(); it != entitiesToDestroy.rend(); ++it)
        {
            m_Registry.destroy(*it);
        }

        m_IsHierarchyDirty = true;
    }

    void Scene::Clear()
    {
        m_SceneName.clear();
        m_SystemName.reset();
        m_Registry.clear();
        m_IsHierarchyDirty = false;
        m_ParentToChildMap.clear();
    }
}  // namespace gce