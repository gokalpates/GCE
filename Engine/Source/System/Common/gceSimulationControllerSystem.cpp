#include "System/Common/gceSimulationControllerSystem.h"

namespace gce
{
    SimulationControllerSystem::SimulationControllerSystem(Services& services)
        : m_SimulationStateService(services.GetSimulationStateService()),
          m_SceneService(services.GetSceneService()),
          m_AssetImporterService(services.GetAssetImporterService()),
          m_SystemService(services.GetSystemService()),
          m_CameraService(services.GetCameraService()),
          m_PreSimulationCamera(nullptr)
    {
    }

    void SimulationControllerSystem::Initialize()
    {
        auto onStateEnter = [this](SimulationState state)
        {
            switch (state)
            {
                case gce::SimulationState::Idle:
                    break;
                case gce::SimulationState::Running:
                    SaveContext();
                    RunSceneSystemInitialize();
                    break;
                default:
                    break;
            }
        };

        auto onStateExit = [this](SimulationState state)
        {
            switch (state)
            {
                case gce::SimulationState::Idle:
                    break;
                case gce::SimulationState::Running:
                    RunSceneSystemShutdown();
                    RestoreContext();
                    break;
                default:
                    break;
            }
        };

        m_SimulationStateService.SetStateSwitchHooks(onStateEnter, onStateExit);
    }

    void SimulationControllerSystem::Update()
    {
        SimulationState state = m_SimulationStateService.GetCurrentState();

        if (state == SimulationState::Idle)
        {
            OnIdle();
        }
        else
        {
            OnRunning();
        }
    }

    void SimulationControllerSystem::Shutdown()
    {
    }

    void SimulationControllerSystem::OnIdle()
    {
        if (m_SceneService.ShouldSceneChange())
        {
            m_SceneService.PerformSceneSwitch();
            m_AssetImporterService.LoadSceneResources();
        }
    }

    void SimulationControllerSystem::OnRunning()
    {
        if (m_SceneService.ShouldSceneChange())
        {
            RunSceneSystemShutdown();

            m_SceneService.PerformSceneSwitch();
            m_AssetImporterService.LoadSceneResources();

            RunSceneSystemInitialize();
        }

        RunSceneSystemUpdate();
    }

    void SimulationControllerSystem::RunSceneSystemInitialize()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto systemName = activeScene.GetSystemName();

        if (systemName)
        {
            auto& sceneSystem = m_SystemService.GetSceneSystem(*systemName);
            sceneSystem.Initialize();
        }
    }

    void SimulationControllerSystem::RunSceneSystemUpdate()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto systemName = activeScene.GetSystemName();

        if (systemName)
        {
            auto& sceneSystem = m_SystemService.GetSceneSystem(*systemName);
            sceneSystem.Update();
        }
    }

    void SimulationControllerSystem::RunSceneSystemShutdown()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto systemName = activeScene.GetSystemName();

        if (systemName)
        {
            auto& sceneSystem = m_SystemService.GetSceneSystem(*systemName);
            sceneSystem.Shutdown();
        }
    }

    void SimulationControllerSystem::SaveContext()
    {
        m_PreSimulationCamera = m_CameraService.GetActiveCamera();

        std::vector<std::string> sceneIDs;
        m_SceneService.GetSceneIDs(sceneIDs);

        const auto& sceneSerializer = m_SceneService.GetSceneSerializer();
        for (const auto& sceneID : sceneIDs)
        {
            auto& scene = m_SceneService.GetScene(sceneID);
            sceneSerializer.Serialize(scene.Get(), m_PreSimulationSceneSnapshots[sceneID]);
        }

        m_PreSimulationSceneID = m_SceneService.GetActiveSceneID();
    }

    void SimulationControllerSystem::RestoreContext()
    {
        m_SceneService.CancelSceneSwitch();

        if (m_SceneService.GetActiveSceneID() != m_PreSimulationSceneID)
        {
            m_SceneService.ScheduleSceneSwitch(m_PreSimulationSceneID);
            m_SceneService.PerformSceneSwitch();
        }

        std::vector<std::string> sceneIDs;
        m_SceneService.GetSceneIDs(sceneIDs);

        const auto& sceneSerializer = m_SceneService.GetSceneSerializer();
        for (const auto& sceneID : sceneIDs)
        {
            if (m_PreSimulationSceneSnapshots.contains(sceneID))
            {
                auto& scene = m_SceneService.GetScene(sceneID);
                sceneSerializer.Deserialize(scene.Get(), m_PreSimulationSceneSnapshots[sceneID]);
            }
            else
            {
                m_SceneService.DestroyScene(sceneID);
            }
        }

        m_AssetImporterService.LoadSceneResources();
        m_PreSimulationSceneSnapshots.clear();

        m_CameraService.SetActiveCamera(m_PreSimulationCamera);
    }
}  // namespace gce