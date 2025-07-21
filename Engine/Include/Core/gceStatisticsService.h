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
            float GetDeltaTimeAsSeconds() const;
            float GetDeltaTimeAsMilliseconds() const;

        private:
            uint64_t m_FrameCount;
            Stopwatch m_FrameStopwatch;
            float m_DeltaTimeSeconds;
            float m_DeltaTimeMilliseconds;
    };
}  // namespace gce