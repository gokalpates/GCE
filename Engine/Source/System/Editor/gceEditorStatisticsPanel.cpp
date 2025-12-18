#include "System/Editor/gceEditorStatisticsPanel.h"

#include <imgui.h>

namespace gce
{
    EditorStatisticsPanel::EditorStatisticsPanel(Services& services)
        : m_StatisticsService(services.GetStatisticsService()),
          m_LoggerService(services.GetLoggerService()),
          m_ValueToDisplay(0.f)
    {
    }

    EditorStatisticsPanel::~EditorStatisticsPanel()
    {
    }

    void EditorStatisticsPanel::Initialize()
    {
        m_DisplayUpdateTimer.Start();
    }

    void EditorStatisticsPanel::Update()
    {
        if (m_DisplayUpdateTimer.GetElapsedSeconds() >= 0.5f)
        {
            m_DisplayUpdateTimer.Reset();
            m_ValueToDisplay = m_StatisticsService.GetDeltaTimeAsMilliseconds();
        }

        if (ImGui::Begin("Statistics"))
        {
            ImGui::Text("Deltatime: %f (milliseconds)", m_ValueToDisplay);
        }
        ImGui::End();
    }

    void EditorStatisticsPanel::Shutdown()
    {
    }
}  // namespace gce