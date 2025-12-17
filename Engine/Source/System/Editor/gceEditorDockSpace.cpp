#include "System/Editor/gceEditorDockSpace.h"

#include <imgui.h>

namespace gce
{
    EditorDockSpace::EditorDockSpace(Services& services)
    {
    }

    void EditorDockSpace::Initialize()
    {
    }

    void EditorDockSpace::Update()
    {
        ImGui::DockSpaceOverViewport(ImGui::GetID("MainDockSpace"), nullptr, ImGuiDockNodeFlags_PassthruCentralNode);
    }

    void EditorDockSpace::Shutdown()
    {
    }
}  // namespace gce