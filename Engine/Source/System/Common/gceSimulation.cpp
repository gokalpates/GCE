#include "System/Common/gceSimulation.h"

#include <imgui.h>

namespace gce
{
    Simulation::Simulation(Services& services)
        : m_SimulationStateService(services.GetSimulationStateService()),
          m_SceneService(services.GetSceneService()),
          m_AssetImporterService(services.GetAssetImporterService()),
          m_SystemService(services.GetSystemService())
    {
    }

    void Simulation::Initialize()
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

    void Simulation::Update()
    {
        if (m_SimulationStateService.GetCurrentState() == SimulationState::Idle)
        {
            OnIdle();
        }
        else
        {
            OnRunning();
        }

        TestUI();
    }

    void Simulation::Shutdown()
    {
    }

    void Simulation::OnIdle()
    {
        if (m_SceneService.ShouldSceneChange())
        {
            m_SceneService.PerformSceneSwitch();
            m_AssetImporterService.LoadSceneResources();
        }
    }

    void Simulation::OnRunning()
    {
        if (m_SceneService.ShouldSceneChange())
        {
            RunSceneSystemShutdown();

            m_SceneService.PerformSceneSwitch();
            m_AssetImporterService.LoadSceneResources();

            RunSceneSystemInitialize();
        }
    }

    void Simulation::RunSceneSystemInitialize()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto systemName = activeScene.GetSystemName();

        if (systemName)
        {
            auto& sceneSystem = m_SystemService.GetSceneSystem(*systemName);
            sceneSystem.Initialize();
        }
    }

    void Simulation::RunSceneSystemShutdown()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto systemName = activeScene.GetSystemName();

        if (systemName)
        {
            auto& sceneSystem = m_SystemService.GetSceneSystem(*systemName);
            sceneSystem.Shutdown();
        }
    }

    void Simulation::TestUI()
    {
        if (ImGui::Begin("Simulation state switch debug ui."))
        {
            std::string currentStateText = "none";
            if (m_SimulationStateService.GetCurrentState() == SimulationState::Idle)
            {
                currentStateText = "idle";
            }
            else
            {
                currentStateText = "running";
            }

            ImGui::Text("Current state: %s", currentStateText.c_str());

            if (ImGui::Button("Play"))
            {
                m_SimulationStateService.ScheduleStateSwitch(SimulationState::Running);
            }

            if (ImGui::Button("Stop"))
            {
                m_SimulationStateService.ScheduleStateSwitch(SimulationState::Idle);
            }

            ImGui::End();
        }
    }
}  // namespace gce