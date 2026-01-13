#include "System/Editor/gceEditorGizmo.h"

#include <im3d.h>
#include <glm/gtc/type_ptr.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_decompose.hpp>

#include "Scene/gceSceneUtilities.h"
#include "Scene/Component/gceEditorSelectedEntityTag.h"
#include "Scene/Component/gceViewRelativeTransformComponent.h"
#include "Scene/Component/gceTransformComponent.h"
#include "Scene/Component/gceHierarchyComponent.h"

namespace gce
{
    EditorGizmo::EditorGizmo(Services& services)
        : m_SceneService(services.GetSceneService()), m_CameraService(services.GetCameraService())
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

        auto* activeCamera = m_CameraService.GetActiveCamera();

        auto& transformComponent = registry.get<TransformComponent>(selectedEntity);
        auto& hierarchyComponent = registry.get<HierarchyComponent>(selectedEntity);
        auto& viewRelativeTransformComponent = registry.get<ViewRelativeTransformComponent>(selectedEntity);

        glm::dmat4 parentInverseMatrix = glm::dmat4(1.0);

        constexpr int32_t kRootLevelEntity = 0;
        if (hierarchyComponent.m_DepthLevel != kRootLevelEntity)
        {
            auto& parentTransformComponent = registry.get<TransformComponent>(hierarchyComponent.m_Parent);
            parentInverseMatrix = glm::inverse(parentTransformComponent.m_GlobalTransform);
        }

        glm::mat4 gizmoMatrix = viewRelativeTransformComponent.m_ViewRelativeTransform;

        if (Im3d::Gizmo("Editor Gizmo", glm::value_ptr(gizmoMatrix)))
        {
            glm::dmat4 worldMatrix = gizmoMatrix;
            worldMatrix[3] += glm::dvec4(activeCamera->GetCameraPosition(), 0.0);

            glm::dmat4 localTransform = parentInverseMatrix * worldMatrix;

            glm::dvec3 scale, translation, skew;
            glm::dquat rotation;
            glm::dvec4 perspective;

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
