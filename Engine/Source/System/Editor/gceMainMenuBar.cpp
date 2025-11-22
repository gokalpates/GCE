#include "System/Editor/gceMainMenuBar.h"

#include <imgui.h>

#include "GUI/gceGUIUtilities.h"
#include "Core/gceCoreUtilities.h"

namespace gce
{
    MainMenuBar::MainMenuBar(Services& services)
        : m_DialogService(services.GetDialogService()),
          m_AssetImporterService(services.GetAssetImporterService()),
          m_PathService(services.GetPathService()),
          m_SceneService(services.GetSceneService())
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
                    OpenScene();
                }

                if (ImGui::MenuItem("Save"))
                {
                    SaveScene();
                }

                if (ImGui::MenuItem("Save As"))
                {
                    SaveAsScene();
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

            ImGui::PushID("ProjectDirectory");
            ImGui::SetNextItemWidth(textSize);
            gui::utils::InputText("", projectDirectory, ImGuiInputTextFlags_ReadOnly);
            ImGui::PopID();

            auto activeSceneName = m_SceneService.GetActiveScene().GetName();
            textSize = ImGui::CalcTextSize(activeSceneName.c_str()).x + 10.f;

            ImGui::PushID("ActiveSceneName");
            ImGui::SetNextItemWidth(textSize);
            gui::utils::InputText("", activeSceneName, ImGuiInputTextFlags_ReadOnly);
            ImGui::PopID();

            RenderSceneContextMenu();

            ImGui::EndMainMenuBar();
        }
    }

    void MainMenuBar::Shutdown()
    {
    }

    void MainMenuBar::OpenScene()
    {
        auto projectDirectory = m_PathService.GetProjectDirectory().string();

        auto openFile = m_DialogService.OpenFile("Open scene", projectDirectory);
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

        m_SceneService.LoadScene(loadingPath);

        auto sceneName = m_PathService.GetPathRelativeToProjectDirectory(loadingPath).value().string();

        m_SceneService.ScheduleSceneSwitch(sceneName);
    }

    void MainMenuBar::SaveScene()
    {
        const auto& activeSceneName = m_SceneService.GetActiveSceneName();
        const auto& activeScene = m_SceneService.GetScene(activeSceneName);

        if (!activeScene.IsExternal())
        {
            SaveAsScene();
        }
        else
        {
            m_SceneService.SaveScene(activeSceneName, m_PathService.Resolve(activeScene.GetSource().value()));
        }
    }

    void MainMenuBar::SaveAsScene()
    {
        auto projectDirectory = m_PathService.GetProjectDirectory().string();

        auto saveFile = m_DialogService.SaveFile("Save scene", projectDirectory);
        if (!saveFile)
        {
            return;
        }

        auto savingPath = saveFile.value();
        if (!m_PathService.IsInsideProjectDirectory(savingPath))
        {
            m_DialogService.Message("GCE", "Selected path is not under project path.");
            return;
        }

        m_SceneService.SaveScene(m_SceneService.GetActiveSceneName(), savingPath);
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

        auto entity = m_AssetImporterService.LoadModelFromFile(loadingPath, AssetLoadMode::ResourcesAndEntities);
        if (entity == entt::null)
        {
            m_DialogService.Message("GCE", "Could not import given model.");
            return;
        }
    }

    void MainMenuBar::RenderSceneContextMenu()
    {
        if (ImGui::BeginPopupContextItem())
        {
            std::vector<std::string> sceneNames;
            m_SceneService.GetSceneNames(sceneNames);

            for (auto& sceneName : sceneNames)
            {
                const auto& scene = m_SceneService.GetScene(sceneName);

                ImGui::PushID(sceneName.c_str());
                if (ImGui::Selectable(scene->GetName().c_str()))
                {
                    m_SceneService.ScheduleSceneSwitch(sceneName);
                }
                ImGui::PopID();
            }

            ImGui::EndPopup();
        }
    }
}  // namespace gce