#include "System/MainSystem.h"

#include "System/FirstSceneSystem.h"
#include "System/SecondSceneSystem.h"

namespace sandbox
{
    MainSystem::MainSystem(gce::Services& services)
        : m_Services(services), m_SystemService(services.GetSystemService())
    {
    }

    MainSystem::~MainSystem()
    {
    }

    void MainSystem::Initialize()
    {
        m_SystemService.AddSceneSystem("First Scene System", std::make_unique<FirstSceneSystem>(m_Services));
        m_SystemService.AddSceneSystem("Second Scene System", std::make_unique<SecondSceneSystem>(m_Services));
    }

    void MainSystem::Update()
    {
    }

    void MainSystem::Shutdown()
    {
    }
}  // namespace sandbox