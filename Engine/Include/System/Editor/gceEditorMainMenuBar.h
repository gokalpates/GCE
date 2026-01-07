#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class EditorMainMenuBar : public ISystem
    {
        public:
            EditorMainMenuBar(Services& services);
            ~EditorMainMenuBar() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void NewScene();
            void OpenScene();
            void SaveScene();
            void SaveAsScene();
            void ImportModel();
            void LoadLayout();
            void SaveLayout();

            void DrawProjectDirectoryTextBox();
            void DrawSceneSelectionComboBox();
            void DrawSceneSystemComboBox();
            void DrawSimulationStateButtons();
            void DrawBuildTypeInformationText();

            DialogService& m_DialogService;
            AssetImporterService& m_AssetImporterService;
            PathService& m_PathService;
            SceneService& m_SceneService;
            GUIService& m_GUIService;
            SystemService& m_SystemService;
            SimulationStateService& m_SimulationStateService;

            uint32_t m_CreatedSceneIndex;
            std::string m_RenamingBuffer;
            std::string m_BuildTypeInformationText;
    };
}  // namespace gce
