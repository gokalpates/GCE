#include "System/Test.h"

#include <imgui.h>

namespace sandbox
{
    Test::Test(gce::Services& services) : m_SceneSystemService(services.GetSceneSystemService())
    {
    }

    Test::~Test()
    {
    }

    void Test::Initialize()
    {
    }

    void Test::Update()
    {
    }

    void Test::Shutdown()
    {
    }
}  // namespace sandbox