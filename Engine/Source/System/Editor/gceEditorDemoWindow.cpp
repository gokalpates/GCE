#include "System/Editor/gceEditorDemoWindow.h"

#include <imgui.h>

namespace gce
{
    EditorDemoWindow::EditorDemoWindow()
    {
    }

    EditorDemoWindow::~EditorDemoWindow()
    {
    }

    void EditorDemoWindow::Initialize()
    {
    }

    void EditorDemoWindow::Update()
    {
        bool isOpen = true;
        ImGui::ShowDemoWindow(&isOpen);
    }

    void EditorDemoWindow::Shutdown()
    {
    }
}  // namespace gce