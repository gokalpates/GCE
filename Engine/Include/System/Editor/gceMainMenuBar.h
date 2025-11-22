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
            void OpenScene();
            void SaveScene();
            void SaveAsScene();
            void ImportModel();

            void RenderSceneContextMenu();

            DialogService& m_DialogService;
            AssetImporterService& m_AssetImporterService;
            PathService& m_PathService;
            SceneService& m_SceneService;
    };
}  // namespace gce
