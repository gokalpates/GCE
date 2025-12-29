#include "Core/gceWindowService.h"

#include "Core/gceException.h"

namespace gce
{
    WindowService::WindowService(const ServiceConfiguration& configuration, LoggerService& loggerService)
        : m_LoggerService(loggerService),
          m_Window(nullptr),
          m_Title(configuration.m_WindowTitle),
          m_Width(configuration.m_WindowWidth),
          m_Height(configuration.m_WindowHeight)
    {
    }

    void WindowService::Initialize()
    {
        if (glfwInit() == false)
        {
            m_LoggerService.Error("Could not initialize GLFW.");
            GCE_THROW_EXCEPTION;
        }

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

        m_Window = glfwCreateWindow(m_Width, m_Height, m_Title.c_str(), nullptr, nullptr);
        if (m_Window == nullptr)
        {
            m_LoggerService.Error("Could not create window.");
            GCE_THROW_EXCEPTION;
        }
    }

    void WindowService::Shutdown()
    {
        glfwDestroyWindow(m_Window);
        glfwTerminate();
    }

    void WindowService::PollEvents() const
    {
        glfwPollEvents();
    }

    void WindowService::WaitEvents() const
    {
        glfwWaitEvents();
    }

    bool WindowService::WindowShouldClose() const
    {
        return glfwWindowShouldClose(m_Window);
    }

    GLFWwindow* WindowService::GetWindow() const
    {
        return m_Window;
    }

    glm::ivec2 WindowService::GetFramebufferSize() const
    {
        int32_t width = 0;
        int32_t height = 0;
        glfwGetFramebufferSize(m_Window, &width, &height);

        return glm::ivec2(width, height);
    }
}  // namespace gce