#pragma once

#include <string>
#include <format>
#include <memory>

#include <spdlog/spdlog.h>

namespace gce
{
    class LoggerService
    {
        public:
            void Initialize();

            void SetLevel(spdlog::level::level_enum level);

            template <typename... Args>
            void Error(spdlog::format_string_t<Args...> format, Args&&... args) const
            {
                m_Logger->error(format, std::forward<Args>(args)...);
            }

            template <typename... Args>
            void Warning(spdlog::format_string_t<Args...> format, Args&&... args) const
            {
                m_Logger->warn(format, std::forward<Args>(args)...);
            }

            template <typename... Args>
            void Info(spdlog::format_string_t<Args...> format, Args&&... args) const
            {
                m_Logger->info(format, std::forward<Args>(args)...);
            }

        private:
            std::shared_ptr<spdlog::logger> m_Logger;
    };
}  // namespace gce
