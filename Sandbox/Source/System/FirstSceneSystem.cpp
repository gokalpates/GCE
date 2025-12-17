#include "System/FirstSceneSystem.h"

namespace sandbox
{
    FirstSceneSystem::FirstSceneSystem(gce::Services& services) : m_LoggerService(services.GetLoggerService())
    {
    }

    void FirstSceneSystem::Initialize()
    {
        m_LoggerService.Info("Initialize first scene system.");
    }

    void FirstSceneSystem::Update()
    {
        m_LoggerService.Info("Update first scene system.");
    }

    void FirstSceneSystem::Shutdown()
    {
        m_LoggerService.Info("Shutdown first scene system.");
    }
}  // namespace sandbox
