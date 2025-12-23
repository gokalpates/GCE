#include "System/Editor/gceEditorMainMenuBar.h"

#include <imgui.h>

#include "GUI/gceGUIUtilities.h"
#include "Core/gceCoreUtilities.h"
#include "Core/gceVersion.h"
#include "Core/gceBuildType.h"

namespace gce
{
    EditorMainMenuBar::EditorMainMenuBar(Services& services)
        : m_DialogService(services.GetDialogService()),
          m_AssetImporterService(services.GetAssetImporterService()),
          m_PathService(services.GetPathService()),
          m_SceneService(services.GetSceneService()),
          m_GUIService(services.GetGUIService()),
          m_SystemService(services.GetSystemService()),
          m_SimulationStateService(services.GetSimulationStateService()),
          m_CreatedSceneIndex(0u),
          m_VersionInformationText(fmt::format("{}.{}.{} | {}",
                                               Version::Major,
                                               Version::Minor,
                                               Version::Patch,
                                               BuildType::IsDebug ? "Debug" : "Release"))
    {
    }

    EditorMainMenuBar::~EditorMainMenuBar()
    {
    }

    void EditorMainMenuBar::Initialize()
    {
    }

    void EditorMainMenuBar::Update()
    {
        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu("File"))
            {
                if (ImGui::MenuItem("New"))
                {
                    NewScene();
                }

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

            if (ImGui::BeginMenu("View"))
            {
                if (ImGui::MenuItem("Load Layout"))
                {
                    LoadLayout();
                }

                if (ImGui::MenuItem("Save Layout"))
                {
                    SaveLayout();
                }

                ImGui::EndMenu();
            }

            DrawProjectDirectoryTextBox();
            DrawSceneSelectionComboBox();
            DrawSceneSystemComboBox();
            DrawSimulationStateButtons();
            DrawVersionInformationText();

            ImGui::EndMainMenuBar();
        }
    }

    void EditorMainMenuBar::Shutdown()
    {
    }

    void EditorMainMenuBar::NewScene()
    {
        auto newSceneID = "New Scene " + std::to_string(m_CreatedSceneIndex);
        m_CreatedSceneIndex += 1u;

        m_SceneService.CreateScene(newSceneID);
        m_SceneService.ScheduleSceneSwitch(newSceneID);
    }

    void EditorMainMenuBar::OpenScene()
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

        auto id = m_PathService.GetPathRelativeToProjectDirectory(loadingPath).value().string();

        m_SceneService.ScheduleSceneSwitch(id);
    }

    void EditorMainMenuBar::SaveScene()
    {
        const auto& activeSceneID = m_SceneService.GetActiveSceneID();
        const auto& activeScene = m_SceneService.GetScene(activeSceneID);

        if (!activeScene.IsExternal())
        {
            SaveAsScene();
        }
        else
        {
            m_SceneService.SaveScene(activeSceneID, m_PathService.Resolve(activeScene.GetSource().value()));
        }
    }

    void EditorMainMenuBar::SaveAsScene()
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

        m_SceneService.SaveScene(m_SceneService.GetActiveSceneID(), savingPath);
    }

    void EditorMainMenuBar::ImportModel()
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

    void EditorMainMenuBar::LoadLayout()
    {
        auto projectDirectory = m_PathService.GetProjectDirectory().string();

        auto openFile = m_DialogService.OpenFile("Load Layout", projectDirectory);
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

        TextFile layoutFile;
        if (!layoutFile.LoadFromDisk(loadingPath))
        {
            m_DialogService.Message("GCE", "Could not load layout file.");
            return;
        }

        m_GUIService.ScheduleLayoutSwitch(layoutFile.GetText());
    }

    void EditorMainMenuBar::SaveLayout()
    {
        auto projectDirectory = m_PathService.GetProjectDirectory().string();

        auto saveFile = m_DialogService.SaveFile("Save Layout", projectDirectory);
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

        TextFile layoutFile;
        layoutFile.GetText() = ImGui::SaveIniSettingsToMemory();

        if (!layoutFile.WriteToDisk(savingPath))
        {
            m_DialogService.Message("GCE", "Could not save layout file.");
            return;
        }
    }

    void EditorMainMenuBar::DrawProjectDirectoryTextBox()
    {
        auto projectDirectory = m_PathService.GetProjectDirectory().string();
        auto textSize = ImGui::CalcTextSize(projectDirectory.c_str()).x + 10.f;

        ImGui::PushID("ProjectDirectory");
        ImGui::SetNextItemWidth(textSize);

        gui::utils::InputText("", projectDirectory, ImGuiInputTextFlags_ReadOnly);

        ImGui::PopID();
    }

    void EditorMainMenuBar::DrawSceneSelectionComboBox()
    {
        bool isRenamingScene = false;

        std::vector<std::string> sceneIDs;
        m_SceneService.GetSceneIDs(sceneIDs);

        auto& activeScene = m_SceneService.GetActiveScene();
        auto activeSceneName = activeScene.GetSceneName();
        auto textSize = ImGui::CalcTextSize(activeSceneName.c_str()).x + 40.f;

        ImGui::PushID("SceneSelectionComboBox");

        ImGui::SetNextItemWidth(textSize);
        if (ImGui::BeginCombo("", activeSceneName.c_str()))
        {
            for (auto& sceneID : sceneIDs)
            {
                auto& scene = m_SceneService.GetScene(sceneID);

                ImGui::PushID(sceneID.c_str());
                if (ImGui::Selectable(scene->GetSceneName().c_str()))
                {
                    m_SceneService.ScheduleSceneSwitch(sceneID);
                }
                ImGui::PopID();

                if (ImGui::BeginPopupContextItem())
                {
                    if (ImGui::Selectable("Rename"))
                    {
                        isRenamingScene = true;
                    }

                    if (ImGui::Selectable("Delete"))
                    {
                        m_SceneService.DestroyScene(sceneID);
                    }

                    ImGui::EndPopup();
                }
            }

            ImGui::EndCombo();
        }

        if (isRenamingScene)
        {
            ImGui::OpenPopup("RenameScenePopup");
            isRenamingScene = false;
        }

        if (ImGui::BeginPopup("RenameScenePopup"))
        {
            ImGui::SetKeyboardFocusHere();

            ImGui::PushID("Rename");
            gui::utils::InputText("", m_RenamingBuffer);
            ImGui::PopID();

            if (ImGui::IsItemDeactivatedAfterEdit())
            {
                activeScene.SetSceneName(m_RenamingBuffer);
                ImGui::CloseCurrentPopup();
            }

            ImGui::EndPopup();
        }

        ImGui::PopID();
    }

    void EditorMainMenuBar::DrawSceneSystemComboBox()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        const auto& systemName = activeScene.GetSystemName();

        auto previewText = systemName.value_or("No Scene System");
        auto textSize = ImGui::CalcTextSize(previewText.c_str()).x + 40.f;

        ImGui::PushID("SceneSystemComboBox");

        ImGui::SetNextItemWidth(textSize);
        if (ImGui::BeginCombo("", previewText.c_str()))
        {
            if (ImGui::Selectable("No Scene System"))
            {
                activeScene.SetSystemName(std::nullopt);
            }

            std::vector<std::string> sceneSystemNames;
            m_SystemService.GetSceneSystemNames(sceneSystemNames);

            for (auto& candicateSystemName : sceneSystemNames)
            {
                if (ImGui::Selectable(candicateSystemName.c_str()))
                {
                    activeScene.SetSystemName(candicateSystemName);
                }
            }

            ImGui::EndCombo();
        }

        ImGui::PopID();
    }

    void EditorMainMenuBar::DrawSimulationStateButtons()
    {
        if (ImGui::Button("Start"))
        {
            m_SimulationStateService.ScheduleStateSwitch(SimulationState::Running);
        }

        if (ImGui::Button("Stop"))
        {
            m_SimulationStateService.ScheduleStateSwitch(SimulationState::Idle);
        }

        SimulationState state = m_SimulationStateService.GetCurrentState();
        const char* simulationStateText = (state == SimulationState::Idle) ? "Idle" : "Running";

        ImGui::Text("%s", simulationStateText);
    }

    void EditorMainMenuBar::DrawVersionInformationText()
    {
        float contentRegionWidth = ImGui::GetWindowContentRegionMax().x;
        float textWidth = ImGui::CalcTextSize(m_VersionInformationText.c_str()).x + 10.f;

        ImGui::SetCursorPosX(contentRegionWidth - textWidth);
        ImGui::TextDisabled("%s", m_VersionInformationText.c_str());
    }
}  // namespace gce