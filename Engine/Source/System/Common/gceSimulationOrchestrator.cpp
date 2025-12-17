#include "System/Common/gceSimulationOrchestrator.h"

#include <imgui.h>

namespace gce
{
    SimulationOrchestrator::SimulationOrchestrator(Services& services)
        : m_SimulationStateService(services.GetSimulationStateService()),
          m_SceneService(services.GetSceneService()),
          m_AssetImporterService(services.GetAssetImporterService()),
          m_SystemService(services.GetSystemService())
    {
    }

    void SimulationOrchestrator::Initialize()
    {
        auto onStateEnter = [this](SimulationState state)
        {
            switch (state)
            {
                case gce::SimulationState::Idle:
                    break;
                case gce::SimulationState::Running:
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
                    break;
                default:
                    break;
            }
        };

        m_SimulationStateService.BindHooks(onStateEnter, onStateExit);
    }

    void SimulationOrchestrator::Update()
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

    void SimulationOrchestrator::Shutdown()
    {
    }

    void SimulationOrchestrator::OnIdle()
    {
        if (m_SceneService.ShouldSceneChange())
        {
            m_SceneService.PerformSceneSwitch();
            m_AssetImporterService.LoadSceneResources();
        }
    }

    void SimulationOrchestrator::OnRunning()
    {
        if (m_SceneService.ShouldSceneChange())
        {
            RunSceneSystemShutdown();

            m_SceneService.PerformSceneSwitch();
            m_AssetImporterService.LoadSceneResources();

            RunSceneSystemInitialize();
        }
    }

    void SimulationOrchestrator::RunSceneSystemInitialize()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto systemName = activeScene.GetSystemName();

        if (systemName)
        {
            auto& sceneSystem = m_SystemService.GetSceneSystem(*systemName);
            sceneSystem.Initialize();
        }
    }

    void SimulationOrchestrator::RunSceneSystemShutdown()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto systemName = activeScene.GetSystemName();

        if (systemName)
        {
            auto& sceneSystem = m_SystemService.GetSceneSystem(*systemName);
            sceneSystem.Shutdown();
        }
    }
}  // namespace gce