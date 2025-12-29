#pragma once

#include <glm/vec2.hpp>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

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

            void PollEvents() const;
            void WaitEvents() const;
            bool WindowShouldClose() const;
            GLFWwindow* GetWindow() const;
            glm::ivec2 GetFramebufferSize() const;

        private:
            LoggerService& m_LoggerService;

            GLFWwindow* m_Window;
            std::string m_Title;
            int m_Width;
            int m_Height;
    };
}  // namespace gce