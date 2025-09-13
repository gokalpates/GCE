#include "System/Editor/gceMainMenuBar.h"

#include <imgui.h>

namespace gce
{
    MainMenuBar::MainMenuBar(gce::Services& services)
    {
    }

    MainMenuBar::~MainMenuBar()
    {
    }

    void MainMenuBar::Initialize()
    {
    }

    void MainMenuBar::Update()
    {
        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu("File"))
            {
                ImGui::EndMenu();
            }

            if (ImGui::BeginMenu("Import"))
            {
                ImGui::EndMenu();
            }

            ImGui::EndMainMenuBar();
        }
    }

    void MainMenuBar::Shutdown()
    {
    }
}  // namespace gce