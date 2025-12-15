#include "System/MainSystem.h"

#include "System/SceneSystem.h"

namespace sandbox
{
    MainSystem::MainSystem(gce::Services& services) : m_Services(services), m_SystemService(services.GetSystemService())
    {
    }

    MainSystem::~MainSystem()
    {
    }

    void MainSystem::Initialize()
    {
        m_SystemService.AddSceneSystem("Scene System", std::make_unique<SceneSystem>(m_Services));
    }

    void MainSystem::Update()
    {
    }

    void MainSystem::Shutdown()
    {
    }
}  // namespace sandbox