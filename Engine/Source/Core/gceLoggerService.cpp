#include "Core/gceLoggerService.h"

#include <iostream>

#include "Core/gceException.h"

namespace gce
{
    namespace
    {
        void SDLCALL LogCallback(void* userdata, int /*category*/, SDL_LogPriority priority, const char* message)
        {
            const char* prefix = "";
            switch (priority)
            {
                case SDL_LOG_PRIORITY_INFO:
                    prefix = "[Info] ";
                    break;
                case SDL_LOG_PRIORITY_WARN:
                    prefix = "[Warning] ";
                    break;
                case SDL_LOG_PRIORITY_ERROR:
                    prefix = "[Error] ";
                    break;
                default:
                    break;
            }

            std::ostream& consoleStream = priority >= SDL_LOG_PRIORITY_WARN ? std::cerr : std::cout;
            consoleStream << prefix << message << "\n";

            auto* fileStream = static_cast<std::ofstream*>(userdata);
            if (fileStream && fileStream->is_open())
            {
                *fileStream << message << std::endl;
                fileStream->flush();
            }
        }
    }  // namespace

    void LoggerService::Initialize()
    {
        m_FileStream.open("Log.txt", std::ios::out | std::ios::trunc);

        if (!m_FileStream.is_open())
        {
            GCE_THROW_EXCEPTION;
        }

        SDL_SetLogOutputFunction(LogCallback,&m_FileStream);
        SDL_SetLogPriority(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_INVALID);
    }

    void LoggerService::SetLevel(SDL_LogPriority level)
    {
        SDL_SetLogPriority(SDL_LOG_CATEGORY_APPLICATION, level);
    }
}  // namespace gce
