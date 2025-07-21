#include "Core/gceStopwatch.h"

namespace gce
{
    Stopwatch::Stopwatch(bool start) : m_IsRunning(false)
    {
        if (start)
        {
            Start();
        }
    }

    void Stopwatch::Start()
    {
        if (!m_IsRunning)
        {
            m_IsRunning = true;
            m_Start = std::chrono::steady_clock::now();
        }
    }

    void Stopwatch::Stop()
    {
        if (m_IsRunning)
        {
            m_End = std::chrono::steady_clock::now();
            m_IsRunning = false;
        }
    }

    void Stopwatch::Reset()
    {
        m_Start = std::chrono::steady_clock::now();
        m_End = m_Start;
        m_IsRunning = true;
    }

    float Stopwatch::GetElapsedSeconds() const
    {
        if (m_IsRunning)
        {
            return std::chrono::duration<float>(std::chrono::steady_clock::now() - m_Start).count();
        }
        
        if (m_End > m_Start)
        {
            return std::chrono::duration<float>(m_End - m_Start).count();
        }

        return 0.f;
    }

    float Stopwatch::GetElapsedMilliseconds() const
    {
        if (m_IsRunning)
        {
            return std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - m_Start).count();
        }

        if (m_End > m_Start)
        {
            return std::chrono::duration<float, std::milli>(m_End - m_Start).count();
        }

        return 0.f;
    }

    bool Stopwatch::IsRunning() const
    {
        return m_IsRunning;
    }
}  // namespace gce
