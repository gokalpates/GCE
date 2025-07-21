#include "System/Editor/gceDemoWindow.h"

#include <imgui.h>

namespace gce
{
    DemoWindow::DemoWindow()
    {
    }

    DemoWindow::~DemoWindow()
    {
    }

    void DemoWindow::Initialize()
    {
    }

    void DemoWindow::Update()
    {
        bool isOpen = true;
        ImGui::ShowDemoWindow(&isOpen);
    }

    void DemoWindow::Shutdown()
    {
    }
}  // namespace gce