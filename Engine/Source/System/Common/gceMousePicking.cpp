#include "System/Common/gceMousePicking.h"

#include "Core/gceStateKeys.h"
#include "Scene/gceSceneUtilities.h"

namespace gce
{
    MousePicking::MousePicking(Services& services)
        : m_SceneService(services.GetSceneService()),
          m_StateService(services.GetStateService()),
          m_InputService(services.GetInputService()),
          m_WasMouseLeftDown(false)
    {
    }

    void MousePicking::Initialize()
    {
        m_StateService.Register<bool>(StateKeys::System::Common::MousePickingEnabled, true);
    }

    void MousePicking::Update()
    {
        auto mousePickingEnabled = m_StateService.TryGet<bool>(StateKeys::System::Common::MousePickingEnabled);
        if (!mousePickingEnabled)
        {
            return;
        }

        if (!mousePickingEnabled.value())
        {
            return;
        }

        auto isMouseLeftDown = m_InputService.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT);
        auto isFirstDown = isMouseLeftDown && !m_WasMouseLeftDown;
        m_WasMouseLeftDown = isMouseLeftDown;

        if (isFirstDown)
        {
            auto selectedID = m_StateService.TryGet<uint32_t>(StateKeys::Renderer::MousePickingSelected);
            if (!selectedID)
            {
                return;
            }

            auto& activeScene = m_SceneService.GetActiveScene();
            auto& registry = activeScene.GetRegistry();

            auto entity = static_cast<entt::entity>(*selectedID);
            if (entity == entt::null)
            {
                scene::utils::RemoveAllEditorSelections(registry);
                return;
            }

            if (entity == scene::utils::GetEditorSelectedEntity(registry))
            {
                return;
            }

            scene::utils::RemoveAllEditorSelections(registry);
            registry.emplace<EditorSelectedEntityTag>(entity);
        }
    }

    void MousePicking::Shutdown()
    {
    }
}  // namespace gce