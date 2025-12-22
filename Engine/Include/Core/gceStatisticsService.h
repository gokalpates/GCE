#pragma once

#include "Core/gceStopwatch.h"

namespace gce
{
    class StatisticsService
    {
        public:
            StatisticsService();

            void BeginFrame();
            void EndFrame();

            const uint64_t& GetFrameCount() const;
            double GetDeltaTimeAsSeconds() const;
            double GetDeltaTimeAsMilliseconds() const;

        private:
            uint64_t m_FrameCount;
            Stopwatch m_FrameStopwatch;
            double m_DeltaTimeSeconds;
            double m_DeltaTimeMilliseconds;
    };
}  // namespace gce