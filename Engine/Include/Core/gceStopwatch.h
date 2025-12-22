#pragma once

#include <chrono>

namespace gce
{
	class Stopwatch
	{
        public:
            Stopwatch(bool start = false);

			void Start();
            void Stop();
            void Reset();

            double GetElapsedSeconds() const;
            double GetElapsedMilliseconds() const;
            bool IsRunning() const;
        private:
            bool m_IsRunning;
            std::chrono::time_point<std::chrono::steady_clock> m_Start;
            std::chrono::time_point<std::chrono::steady_clock> m_End;
	};
}
