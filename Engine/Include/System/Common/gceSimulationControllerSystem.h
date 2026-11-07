#pragma once

#include <string>
#include <unordered_map>

#include <Core/gceISystem.h>
#include <Core/gceServices.h>
#include <Core/gceTextFile.h>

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
            std::string m_PreSimulationSceneID;
            std::unordered_map<std::string, gce::TextFile> m_PreSimulationSceneSnapshots;
    };
}  // namespace gce