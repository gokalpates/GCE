#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

namespace gce
{
    class Simulation : public ISystem
    {
        public:
            Simulation(Services& services);

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void OnIdle();
            void OnRunning();

            void RunSceneSystemInitialize();
            void RunSceneSystemShutdown();

            void TestUI();

            SimulationStateService& m_SimulationStateService;
            SceneService& m_SceneService;
            AssetImporterService& m_AssetImporterService;
            SystemService& m_SystemService;
    };
}  // namespace gce