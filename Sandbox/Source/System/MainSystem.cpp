#include "System/MainSystem.h"

#include <im3d.h>

#include "System/FirstSceneSystem.h"
#include "System/SecondSceneSystem.h"

namespace sandbox
{
    MainSystem::MainSystem(gce::Services& services)
        : m_Services(services), m_SystemService(services.GetSystemService()), m_CameraService(services.GetCameraService())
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
        glm::vec3 cameraPosition = m_CameraService.GetCameraPosition();

        Im3d::DrawLine(Im3d::Vec3(0.f - cameraPosition.x, 0.f - cameraPosition.y, 0.f - cameraPosition.z),
                       Im3d::Vec3(1.f - cameraPosition.x, 0.f - cameraPosition.y, 0.f - cameraPosition.z), 1.f,
                       Im3d::Color_Green);
    }

    void MainSystem::Shutdown()
    {
    }
}  // namespace sandbox