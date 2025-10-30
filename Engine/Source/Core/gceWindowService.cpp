#include "Core/gceWindowService.h"

#include "Core/gceException.h"

namespace gce
{
    WindowService::WindowService(LoggerService& loggerService)
        : m_LoggerService(loggerService), m_Window(nullptr), m_Title("GCEngine Application"), m_Width(800), m_Height(600)
    {
    }

    void WindowService::Initialize()
    {
        if (glfwInit() == false)
        {
            m_LoggerService.Error("Could not initialize GLFW.");
            GCE_THROW_EXCEPTION;
        }

        GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
        if (primaryMonitor)
        {
            const GLFWvidmode* videoMode = glfwGetVideoMode(primaryMonitor);
            if (videoMode)
            {
                m_Width = videoMode->width;
                m_Height = videoMode->height;
            }
        }

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

        m_Window = glfwCreateWindow(m_Width, m_Height, m_Title.c_str(), nullptr, nullptr);
        if (m_Window == nullptr)
        {
            m_LoggerService.Error("Could not create window.");
            GCE_THROW_EXCEPTION;
        }

        glfwSetWindowPos(m_Window, 0, 0);
    }

    void WindowService::Shutdown()
    {
        glfwDestroyWindow(m_Window);
        glfwTerminate();
    }

    bool WindowService::WindowShouldClose() const
    {
        return glfwWindowShouldClose(m_Window);
    }

    glm::ivec2 WindowService::GetFramebufferSize() const
    {
        int32_t width = 0;
        int32_t height = 0;
        glfwGetFramebufferSize(m_Window, &width, &height);

        return glm::ivec2(width, height);
    }

    void WindowService::WaitEvents() const
    {
        glfwWaitEvents();
    }

    GLFWwindow* WindowService::GetWindow() const
    {
        return m_Window;
    }
}  // namespace gce