#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class MainMenuBar : public ISystem
    {
        public:
            MainMenuBar(Services& services);
            ~MainMenuBar() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void NewScene();
            void OpenScene();
            void SaveScene();
            void SaveAsScene();
            void ImportModel();

            void DrawProjectDirectoryTextBox();
            void DrawSceneComboBox();

            DialogService& m_DialogService;
            AssetImporterService& m_AssetImporterService;
            PathService& m_PathService;
            SceneService& m_SceneService;
            DebugDrawService& m_DebugDrawService;

            uint32_t m_CreatedSceneIndex;
            std::string m_RenamingBuffer;
    };
}  // namespace gce
