#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

namespace gce
{
    class SimulationControllerSystem : public ISystem
    {
        public:
            SimulationControllerSystem(Services& services);

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void OnIdle();
            void OnRunning();

            void RunSceneSystemInitialize();
            void RunSceneSystemUpdate();
            void RunSceneSystemShutdown();

            void SaveContext();
            void RestoreContext();

            SimulationStateService& m_SimulationStateService;
            SceneService& m_SceneService;
            AssetImporterService& m_AssetImporterService;
            SystemService& m_SystemService;
            CameraService& m_CameraService;

            ICamera* m_PreSimulationCamera;
    };
}  // namespace gce