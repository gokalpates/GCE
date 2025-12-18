#include "System/SecondSceneSystem.h"

namespace sandbox
{
    SecondSceneSystem::SecondSceneSystem(gce::Services& services) : m_LoggerService(services.GetLoggerService())
    {
    }

    void SecondSceneSystem::Initialize()
    {
        m_LoggerService.Info("Initialize second scene system.");
    }

    void SecondSceneSystem::Update()
    {
        m_LoggerService.Info("Update second scene system.");
    }

    void SecondSceneSystem::Shutdown()
    {
        m_LoggerService.Info("Shutdown second scene system.");
    }
}  // namespace sandbox