#include "Core/gceWindowService.h"

#include <imgui_impl_sdl3.h>

#include "Core/gceException.h"

namespace gce
{
    WindowService::WindowService(const ServiceConfiguration& configuration, LoggerService& loggerService)
        : m_LoggerService(loggerService),
          m_Window(nullptr),
          m_Title(configuration.m_WindowTitle),
          m_Width(configuration.m_WindowWidth),
          m_Height(configuration.m_WindowHeight),
          m_IsRunning(true)
    {
    }

    void WindowService::Initialize()
    {
        if (!SDL_InitSubSystem(SDL_INIT_VIDEO))
        {
            m_LoggerService.Error("Could not initialize SDL.");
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
        SDL_Quit();
    }

    void WindowService::PollEvents()
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL3_ProcessEvent(&event);

            switch (event.type)
            {
                case SDL_EVENT_QUIT:
                case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                    m_IsRunning = false;
                    break;
                default:
                    break;
            }
        }
    }

    void WindowService::WaitEvents() const
    {
        SDL_Event event;
        SDL_WaitEvent(&event);
    }

    bool WindowService::IsRunning() const
    {
        return m_IsRunning;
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