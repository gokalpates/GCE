#include "System/Common/gceSceneSystemUpdateExecutor.h"

namespace gce
{
    SceneSystemUpdateExecutor::SceneSystemUpdateExecutor(Services& services)
        : m_SceneService(services.GetSceneService()),
          m_SystemService(services.GetSystemService()),
          m_SimulationStateService(services.GetSimulationStateService())
    {
    }

    void SceneSystemUpdateExecutor::Initialize()
    {
    }

    void SceneSystemUpdateExecutor::Update()
    {
        SimulationState state = m_SimulationStateService.GetCurrentState();

        if (state == SimulationState::Running)
        {
            RunSceneSystemUpdate();
        }
    }

    void SceneSystemUpdateExecutor::Shutdown()
    {
    }

    void SceneSystemUpdateExecutor::RunSceneSystemUpdate()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto systemName = activeScene.GetSystemName();

        if (systemName)
        {
            auto& sceneSystem = m_SystemService.GetSceneSystem(*systemName);
            sceneSystem.Update();
        }
    }
}  // namespace gce