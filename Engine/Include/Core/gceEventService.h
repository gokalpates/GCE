#pragma once

#include <vector>
#include <functional>

#include <SDL3/SDL.h>

#include "Core/gceLoggerService.h"

namespace gce
{
    class EventService
    {
        public:
            EventService(LoggerService& loggerService);
            ~EventService();

            void Initialize();
            void Shutdown();

            void AddEventListener(std::function<void(const SDL_Event*)> listener);
            void PollEvents();
            void WaitEvents();

        private:
            LoggerService& m_LoggerService;

            std::vector<std::function<void(const SDL_Event*)>> m_Listeners;
    };
}  // namespace gce