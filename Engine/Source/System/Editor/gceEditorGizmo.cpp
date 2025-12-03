#include "System/Editor/gceEditorGizmo.h"

#include <im3d.h>
#include <glm/gtc/type_ptr.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_decompose.hpp>

#include "Core/gceStateKeys.h"
#include "Scene/gceSceneUtilities.h"
#include "Scene/Component/gceEditorSelectedEntityTag.h"
#include "Scene/Component/gceTransformComponent.h"
#include "Scene/Component/gceHierarchyComponent.h"

namespace gce
{
    EditorGizmo::EditorGizmo(Services& services)
        : m_SceneService(services.GetSceneService()), m_StateService(services.GetStateService())
    {
    }

    EditorGizmo::~EditorGizmo()
    {
    }

    void EditorGizmo::Initialize()
    {
    }

    void EditorGizmo::Update()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto& registry = activeScene.GetRegistry();

        auto selectedEntity = scene::utils::GetEditorSelectedEntity(registry);
        if (selectedEntity == entt::null)
        {
            return;
        }

        auto& transformComponent = registry.get<TransformComponent>(selectedEntity);
        auto& hierarchyComponent = registry.get<HierarchyComponent>(selectedEntity);

        glm::mat4 inverseMatrix = glm::mat4(1.f);

        constexpr int32_t kRootLevelEntity = 0u;
        if (hierarchyComponent.m_DepthLevel != kRootLevelEntity)
        {
            auto& parentTransformComponent = registry.get<TransformComponent>(hierarchyComponent.m_Parent);
            inverseMatrix = glm::inverse(parentTransformComponent.m_GlobalTransform);
        }

        if (Im3d::GetHotId())
        {
            m_StateService.Set<bool>(StateKeys::System::Common::MousePickingEnabled, false);
        }
        else
        {
            m_StateService.Set<bool>(StateKeys::System::Common::MousePickingEnabled, true);
        }

        if (Im3d::Gizmo("Editor Gizmo", glm::value_ptr(transformComponent.m_GlobalTransform)))
        {
            glm::vec3 scale;
            glm::quat rotation;
            glm::vec3 translation;
            glm::vec3 skew;
            glm::vec4 perspective;

            auto localTransform = inverseMatrix * transformComponent.m_GlobalTransform;

            if (glm::decompose(localTransform, scale, rotation, translation, skew, perspective))
            {
                transformComponent.m_LocalPosition = translation;
                transformComponent.m_LocalRotation = glm::degrees(glm::eulerAngles(rotation));
                transformComponent.m_LocalScale = scale;

                activeScene.SetEntityTransformDirty(selectedEntity);
            }
        }
    }

    void EditorGizmo::Shutdown()
    {
    }
}  // namespace gce
