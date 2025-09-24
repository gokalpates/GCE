#include "System/Editor/gceMainMenuBar.h"

#include <imgui.h>

#include "GUI/gceGUIUtilities.h"
#include "Core/gceCoreUtilities.h"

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

        auto loadingOperation = m_DialogService.OpenFile("Import model", baseResourcePath);
        if (!loadingOperation)
        {
            return;
        }

        auto loadingPath = loadingOperation.value();

        if (!core::utils::IsSubPath(baseResourcePath, loadingPath))
        {
            m_DialogService.Message("GCE", "Given path is not under base resource path.");
            return;
        }

        auto entity = m_AssetImporterService.LoadModelFromFile(loadingPath);
        if (entity == entt::null)
        {
            m_DialogService.Message("GCE", "Could not load given model.");
            return;
        }
    }
}  // namespace gce