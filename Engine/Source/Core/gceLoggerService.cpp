#include "Core/gceLoggerService.h"

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

namespace gce
{
    void LoggerService::Initialize()
    {
        auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        auto fileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>("Log.txt", true);
        std::vector<spdlog::sink_ptr> sinks{consoleSink, fileSink};

        m_Logger = std::make_shared<spdlog::logger>("Logger", sinks.begin(), sinks.end());
        m_Logger->flush_on(spdlog::level::trace);
    }

    void LoggerService::SetLevel(spdlog::level::level_enum level)
    {
        m_Logger->set_level(level);
    }
}  // namespace gce
