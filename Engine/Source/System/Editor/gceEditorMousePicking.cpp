#include "System/Editor/gceEditorMousePicking.h"

#include <imgui.h>
#include <im3d.h>

#include "Core/gceStateKeys.h"
#include "Scene/gceSceneUtilities.h"

namespace gce
{
    EditorMousePicking::EditorMousePicking(Services& services)
        : m_SceneService(services.GetSceneService()),
          m_StateService(services.GetStateService()),
          m_InputService(services.GetInputService()),
          m_WasMouseLeftDown(false)
    {
    }

    void EditorMousePicking::Initialize()
    {
    }

    void EditorMousePicking::Update()
    {
        if (ImGui::IsAnyItemHovered() || Im3d::GetHotId())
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

    void EditorMousePicking::Shutdown()
    {
    }
}  // namespace gce