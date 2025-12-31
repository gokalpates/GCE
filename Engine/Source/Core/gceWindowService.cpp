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
        if (!SDL_InitSubSystem(SDL_INIT_VIDEO))
        {
            m_LoggerService.Error("Could not initialize SDL video subsystem.");
            GCE_THROW_EXCEPTION;
        }

        m_Window = SDL_CreateWindow(m_Title.c_str(), m_Width, m_Height, SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE);
        if (m_Window == nullptr)
        {
            m_LoggerService.Error("Could not create window.");
            GCE_THROW_EXCEPTION;
        }
    }

    void WindowService::Shutdown()
    {
        SDL_DestroyWindow(m_Window);
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
    }

    SDL_Window* WindowService::GetWindow() const
    {
        return m_Window;
    }

    glm::ivec2 WindowService::GetFramebufferSize() const
    {
        glm::ivec2 framebufferSize(0);
        SDL_GetWindowSizeInPixels(m_Window, &framebufferSize.x, &framebufferSize.y);
        return framebufferSize;
    }

    bool WindowService::IsWindowMinimized() const
    {
        return (SDL_GetWindowFlags(m_Window) & SDL_WINDOW_MINIMIZED) != 0;
    }

    bool WindowService::IsWindowMaximized() const
    {
        return (SDL_GetWindowFlags(m_Window) & SDL_WINDOW_MAXIMIZED) != 0;
    }
}  // namespace gce