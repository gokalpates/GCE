#include "System/SceneSystem.h"

namespace sandbox
{
    SceneSystem::SceneSystem(gce::Services& services) : m_LoggerService(services.GetLoggerService())
    {
    }

    void SceneSystem::Initialize()
    {
        m_LoggerService.Info("!INITIALIZE SCENE SYSTEM!");
    }

    void SceneSystem::Update()
    {
        m_LoggerService.Info("!UPDATE SCENE SYSTEM!");
    }

    void SceneSystem::Shutdown()
    {
        m_LoggerService.Info("!SHUTDOWN SCENE SYSTEM!");
    }
}  // namespace sandbox
