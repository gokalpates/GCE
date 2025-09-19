#include "System/Editor/gceMainMenuBar.h"

#include <imgui.h>

#include "GUI/gceGUIUtilities.h"

namespace gce
{
    MainMenuBar::MainMenuBar(Services& services)
        : m_DialogService(services.GetDialogService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_AssetImporterService(services.GetAssetImporterService())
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
                if (ImGui::MenuItem("Open"))
                {
                }

                if (ImGui::MenuItem("Save"))
                {
                }

                if (ImGui::MenuItem("Save as"))
                {
                }

                ImGui::EndMenu();
            }

            if (ImGui::BeginMenu("Import"))
            {
                if (ImGui::MenuItem("Model"))
                {
                    ImportModel();
                }

                ImGui::EndMenu();
            }

            if (ImGui::BeginMenu("View"))
            {
                ImGui::EndMenu();
            }

            auto baseResourcePath = m_ResourceManagerService.GetBaseResourcePath().string();
            auto textSize = ImGui::CalcTextSize(baseResourcePath.c_str()).x + 10.f;

            ImGui::SetNextItemWidth(textSize);
            gui::utils::InputText("", baseResourcePath, ImGuiInputTextFlags_ReadOnly);

            ImGui::EndMainMenuBar();
        }
    }

    void MainMenuBar::Shutdown()
    {
    }

    void MainMenuBar::ImportModel()
    {
        auto baseResourcePath = m_ResourceManagerService.GetBaseResourcePath().string();

        auto loadingPath = m_DialogService.OpenFile("Import model", baseResourcePath);
        if (loadingPath)
        {
            m_DialogService.Message("Import model", "Loading model.");
        }
    }
}  // namespace gce