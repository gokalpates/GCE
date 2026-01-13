#include "System/Common/gceViewRelativeTransformSystem.h"

#include "Scene/Component/gceTransformComponent.h"
#include "Scene/Component/gceViewRelativeTransformComponent.h"

namespace gce
{
    ViewRelativeTransformSystem::ViewRelativeTransformSystem(Services& services)
        : m_SceneService(services.GetSceneService()), m_CameraService(services.GetCameraService())
    {
    }

    void ViewRelativeTransformSystem::Initialize()
    {
    }

    void ViewRelativeTransformSystem::Update()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto& registry = activeScene.GetRegistry();

        auto* activeCamera = m_CameraService.GetActiveCamera();
        const glm::dvec3& viewPosition = activeCamera->GetCameraPosition();

        auto globalTransformView = registry.view<TransformComponent>();
        for (auto& entity : globalTransformView)
        {
            const auto& transformComponent = globalTransformView.get<TransformComponent>(entity);

            glm::dmat4 globalTransformWithoutTranslation = transformComponent.m_GlobalTransform;
            globalTransformWithoutTranslation[3] = glm::dvec4(0.0, 0.0, 0.0, 1.0);

            glm::dvec3 globalTranslation = transformComponent.m_GlobalTransform[3];
            glm::dvec3 viewRelativeTranslation = globalTranslation - viewPosition;

            glm::dmat4 viewRelativeTransform = globalTransformWithoutTranslation;
            viewRelativeTransform[3] = glm::dvec4(viewRelativeTranslation, 1.0);

            registry.emplace_or_replace<ViewRelativeTransformComponent>(entity, glm::mat4(viewRelativeTransform));
        }
    }

    void ViewRelativeTransformSystem::Shutdown()
    {
    }
}  // namespace gce