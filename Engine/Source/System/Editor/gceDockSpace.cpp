#include "System/Editor/gceDockSpace.h"

#include <imgui.h>

namespace gce
{
    DockSpace::DockSpace(Services& services)
    {
    }

    void DockSpace::Initialize()
    {
    }

    void DockSpace::Update()
    {
        ImGui::DockSpaceOverViewport(ImGui::GetID("MainDockSpace"), nullptr, ImGuiDockNodeFlags_PassthruCentralNode);
    }

    void DockSpace::Shutdown()
    {
    }
}  // namespace gce