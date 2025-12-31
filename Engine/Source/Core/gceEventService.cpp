#include "Core/gceEventService.h"

#include "Core/gceException.h"

namespace gce
{
    EventService::EventService(LoggerService& loggerService) : m_LoggerService(loggerService)
    {
    }

    EventService::~EventService()
    {
    }

    void EventService::Initialize()
    {
        if (!SDL_InitSubSystem(SDL_INIT_EVENTS))
        {
            m_LoggerService.Error("Could not initialize SDL events subsystem.");
            GCE_THROW_EXCEPTION;
        }
    }

    void EventService::Shutdown()
    {
        SDL_QuitSubSystem(SDL_INIT_EVENTS);

        // NOTE:
        // SDL lifetime management does not conceptually belong to EventService.
        // A dedicated PlatformService should own SDL_Quit.
        //
        // For now, EventService is the first and last user of SDL, so we
        // deliberately centralize SDL shutdown here to keep the system controlled
        // until a platform abstraction is introduced. (Quite uncertain.)
        SDL_Quit();
    }

    void EventService::AddEventListener(std::function<void(const SDL_Event*)> listener)
    {
        m_Listeners.push_back(std::move(listener));
    }

    void EventService::PollEvents()
    {
        SDL_Event event{};
        while (SDL_PollEvent(&event))
        {
            for (auto& listener : m_Listeners)
            {
                listener(&event);
            }
        }
    }

    void EventService::WaitEvents()
    {
        SDL_Event event{};
        SDL_WaitEvent(&event);
    }
}  // namespace gce