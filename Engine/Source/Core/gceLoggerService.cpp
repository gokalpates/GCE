#include "Core/gceLoggerService.h"

#include <iostream>

#include "Core/gceException.h"

namespace gce
{
    namespace
    {
        void SDLCALL CustomLogOutput(void* userdata, int category, SDL_LogPriority priority, const char* message)
        {
            std::cout << message << "\n";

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

        SDL_SetLogOutputFunction(CustomLogOutput, &m_FileStream);
        SDL_SetLogPriority(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_INVALID);
    }

    void LoggerService::SetLevel(SDL_LogPriority level)
    {
        SDL_SetLogPriority(SDL_LOG_CATEGORY_APPLICATION, level);
    }
}  // namespace gce
