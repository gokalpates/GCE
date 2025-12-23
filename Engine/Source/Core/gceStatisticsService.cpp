#include "Core/gceStatisticsService.h"

namespace gce
{
    StatisticsService::StatisticsService() : m_FrameCount(0ull), m_DeltaTimeSeconds(0.0), m_DeltaTimeMilliseconds(0.0)
    {
    }

    void StatisticsService::BeginFrame()
    {
        m_FrameStopwatch.Start();
    }

    void StatisticsService::EndFrame()
    {
        ++m_FrameCount;

        m_FrameStopwatch.Stop();

        m_DeltaTimeSeconds = m_FrameStopwatch.GetElapsedSeconds();
        m_DeltaTimeMilliseconds = m_FrameStopwatch.GetElapsedMilliseconds();
    }

    const uint64_t& StatisticsService::GetFrameCount() const
    {
        return m_FrameCount;
    }

    double StatisticsService::GetDeltaTimeAsSeconds() const
    {
        return m_DeltaTimeSeconds;
    }
    double StatisticsService::GetDeltaTimeAsMilliseconds() const
    {
        return m_DeltaTimeMilliseconds;
    }
}  // namespace gce