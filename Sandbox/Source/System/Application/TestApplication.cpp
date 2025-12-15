#include "System/Application/TestApplication.h"

#include <imgui.h>

#include "System/Scene/TestScene.h"

namespace sandbox
{
    TestApplication::TestApplication(gce::Services& services)
        : m_Services(services), m_SceneSystemService(services.GetSceneSystemService())
    {
    }

    TestApplication::~TestApplication()
    {
    }

    void TestApplication::Initialize()
    {
        m_SceneSystemService.AddSystem("TestScene", std::make_unique<TestScene>(m_Services));
    }

    void TestApplication::Update()
    {
    }

    void TestApplication::Shutdown()
    {
    }
}  // namespace sandbox