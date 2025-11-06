#include "System/Editor/gceMainMenuBar.h"

#include <imgui.h>

#include "GUI/gceGUIUtilities.h"
#include "Core/gceCoreUtilities.h"

namespace gce
{
    MainMenuBar::MainMenuBar(Services& services)
        : m_DialogService(services.GetDialogService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_AssetImporterService(services.GetAssetImporterService()),
          m_PathService(services.GetPathService())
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

            auto projectDirectory = m_PathService.GetProjectDirectory().string();
            auto textSize = ImGui::CalcTextSize(projectDirectory.c_str()).x + 10.f;

            ImGui::SetNextItemWidth(textSize);
            gui::utils::InputText("", projectDirectory, ImGuiInputTextFlags_ReadOnly);

            ImGui::EndMainMenuBar();
        }
    }

    void MainMenuBar::Shutdown()
    {
    }

    void MainMenuBar::ImportModel()
    {
        auto projectDirectory = m_PathService.GetProjectDirectory().string();

        auto openFile = m_DialogService.OpenFile("Import model", projectDirectory);
        if (!openFile)
        {
            return;
        }

        auto loadingPath = openFile.value();
        if (!m_PathService.IsInsideProjectDirectory(loadingPath))
        {
            m_DialogService.Message("GCE", "Selected path is not under project path.");
            return;
        }

        //auto relativePath = m_PathService.GetPathRelativeToProjectDirectory(loadingPath);

        auto entity = m_AssetImporterService.LoadModelFromFile(loadingPath);
        if (entity == entt::null)
        {
            m_DialogService.Message("GCE", "Could not load given model.");
            return;
        }
    }
}  // namespace gce