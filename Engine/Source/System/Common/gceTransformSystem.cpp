#include "System/Common/gceTransformSystem.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "Scene/Component/gceTransformComponent.h"
#include "Scene/Component/gceHierarchyComponent.h"
#include "Scene/Component/gceLocalTransformDirtyTag.h"
#include "Scene/Component/gceGlobalTransformDirtyTag.h"

namespace gce
{
    TransformSystem::TransformSystem(Services& services) : m_SceneService(services.GetSceneService())
    {
    }

    TransformSystem::~TransformSystem()
    {
    }

    void TransformSystem::Initialize()
    {
    }

    void TransformSystem::Update()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto& registry = activeScene.GetRegistry();

        if (activeScene.IsHierarchyDirty())
        {
            activeScene.RebuildHierarchy();
        }

        auto localTransformView = registry.view<TransformComponent, LocalTransformDirtyTag>();
        for (auto& entity : localTransformView)
        {
            auto& transformComponent = localTransformView.get<TransformComponent>(entity);

            glm::mat4 translation = glm::translate(glm::mat4(1.0f), transformComponent.m_LocalPosition);
            glm::mat4 rotation = glm::mat4_cast(glm::quat(glm::radians(transformComponent.m_LocalRotation)));
            glm::mat4 scale = glm::scale(glm::mat4(1.0f), transformComponent.m_LocalScale);

            transformComponent.m_LocalTransform = translation * rotation * scale;

            activeScene.DFSTraverse(entity,
                                    [&](entt::entity entity) { registry.emplace_or_replace<GlobalTransformDirtyTag>(entity); });
        }

        registry.clear<LocalTransformDirtyTag>();

        registry.sort<GlobalTransformDirtyTag, HierarchyComponent>();

        auto globalTransformView = registry.view<HierarchyComponent, TransformComponent, GlobalTransformDirtyTag>();
        for (auto& entity : globalTransformView)
        {
            auto& hierarchyComponent = globalTransformView.get<HierarchyComponent>(entity);
            auto& transformComponent = globalTransformView.get<TransformComponent>(entity);

            constexpr int32_t kRootLevelEntity = 0;
            if (hierarchyComponent.m_DepthLevel == kRootLevelEntity)
            {
                transformComponent.m_GlobalTransform = transformComponent.m_LocalTransform;
            }
            else
            {
                auto& parentTransformComponent = globalTransformView.get<TransformComponent>(hierarchyComponent.m_Parent);
                transformComponent.m_GlobalTransform =
                    parentTransformComponent.m_GlobalTransform * transformComponent.m_LocalTransform;
            }
        }

        registry.clear<GlobalTransformDirtyTag>();
    }

    void TransformSystem::Shutdown()
    {
    }
}  // namespace gce