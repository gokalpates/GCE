#pragma once

#include <glm/vec2.hpp>
#include <SDL3/SDL.h>

#include "Core/gceServiceConfiguration.h"
#include "Core/gceLoggerService.h"

namespace gce
{
    class WindowService
    {
        public:
            WindowService(const ServiceConfiguration& configuration, LoggerService& loggerService);

            void Initialize();
            void Shutdown();

            void PollEvents();
            void WaitEvents() const;
            bool IsRunning() const;
            SDL_Window* GetWindow() const;
            glm::ivec2 GetFramebufferSize() const;
            bool IsWindowMinimized() const;
            bool IsWindowMaximized() const;

        private:
            LoggerService& m_LoggerService;

            SDL_Window* m_Window;
            std::string m_Title;
            int m_Width;
            int m_Height;
            bool m_IsRunning;
    };
}  // namespace gce