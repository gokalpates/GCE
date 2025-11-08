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
            void ImportModel();

            DialogService& m_DialogService;
            ResourceManagerService& m_ResourceManagerService;
            AssetImporterService& m_AssetImporterService;
            PathService& m_PathService;
    };
}  // namespace gce
