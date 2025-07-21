#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

#include "Core/gceStopwatch.h"

namespace gce
{
    class StatisticsPanel : public gce::ISystem
    {
        public:
            explicit StatisticsPanel(Services& services);
            ~StatisticsPanel() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            StatisticsService& m_StatisticsService;
            LoggerService& m_LoggerService;

            Stopwatch m_DisplayUpdateTimer;
            float m_ValueToDisplay;
    };
}  // namespace gce