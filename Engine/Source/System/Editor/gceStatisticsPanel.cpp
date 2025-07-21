#include "System/Editor/gceStatisticsPanel.h"

#include <imgui.h>

namespace gce
{
    StatisticsPanel::StatisticsPanel(Services& services)
        : m_StatisticsService(services.GetStatisticsService()),
          m_LoggerService(services.GetLoggerService()),
          m_ValueToDisplay(0.f)
    {
    }

    StatisticsPanel::~StatisticsPanel()
    {
    }

    void StatisticsPanel::Initialize()
    {
        m_DisplayUpdateTimer.Start();
    }

    void StatisticsPanel::Update()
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

    void StatisticsPanel::Shutdown()
    {
    }
}  // namespace gce