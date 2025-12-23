#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

#include "Core/gceStopwatch.h"

namespace gce
{
    class EditorStatisticsPanel : public gce::ISystem
    {
        public:
            explicit EditorStatisticsPanel(Services& services);
            ~EditorStatisticsPanel() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            StatisticsService& m_StatisticsService;
            LoggerService& m_LoggerService;

            Stopwatch m_DisplayUpdateTimer;
            double m_ValueToDisplay;
    };
}  // namespace gce