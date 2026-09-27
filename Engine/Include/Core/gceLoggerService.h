#pragma once

#include <fstream>
#include <string>
#include <format>

#include <SDL3/SDL_log.h>

namespace gce
{
    class LoggerService
    {
        public:
            void Initialize();

            void SetLevel(SDL_LogPriority level);

            template <typename... Args>
            void Info(std::format_string<Args...> format, Args&&... args) const
            {
                Log(SDL_LOG_PRIORITY_INFO, format, std::forward<Args>(args)...);
            }

            template <typename... Args>
            void Warning(std::format_string<Args...> format, Args&&... args) const
            {
                Log(SDL_LOG_PRIORITY_WARN, format, std::forward<Args>(args)...);
            }

            template <typename... Args>
            void Error(std::format_string<Args...> format, Args&&... args) const
            {
                Log(SDL_LOG_PRIORITY_ERROR, format, std::forward<Args>(args)...);
            }

        private:
            template <typename... Args>
            void Log(SDL_LogPriority priority, std::format_string<Args...> format, Args&&... args) const
            {
                std::string message = std::format(format, std::forward<Args>(args)...);
                SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, priority, "%s", message.c_str());
            }

            std::ofstream m_FileStream;
    };
}  // namespace gce
