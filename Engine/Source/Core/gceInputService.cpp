#include "Core/gceInputService.h"

namespace gce
{
    InputService::InputService(WindowService& windowService)
        : m_WindowService(windowService), m_KeyboardState(nullptr), m_CursorEnabled(true)
    {
    }

    void InputService::Initialize()
    {
        m_KeyboardState = SDL_GetKeyboardState(nullptr);
    }

    bool InputService::IsKeyPressed(int scanCode) const
    {
        return m_KeyboardState[scanCode];
    }

    bool InputService::IsKeyReleased(int scanCode) const
    {
        return !m_KeyboardState[scanCode];
    }

    glm::vec2 InputService::GetMousePosition() const
    {
        glm::vec2 mousePosition(0.f);
        SDL_GetMouseState(&mousePosition.x, &mousePosition.y);
        return mousePosition;
    }

    glm::vec2 InputService::GetMouseDelta() const
    {
        glm::vec2 mouseDelta(0.f);
        SDL_GetRelativeMouseState(&mouseDelta.x, &mouseDelta.y);
        return mouseDelta;
    }

    bool InputService::IsMouseButtonPressed(int buttonCode) const
    {
        return (SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_MASK(buttonCode)) != 0;
    }

    bool InputService::IsMouseButtonReleased(int buttonCode) const
    {
        return (SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_MASK(buttonCode)) == 0;
    }

    void InputService::EnableCursor()
    {
        SDL_SetWindowRelativeMouseMode(m_WindowService.GetWindow(), false);
        m_CursorEnabled = true;
    }

    void InputService::DisableCursor()
    {
        SDL_SetWindowRelativeMouseMode(m_WindowService.GetWindow(), true);
        SDL_GetRelativeMouseState(nullptr, nullptr);
        m_CursorEnabled = false;
    }

    bool InputService::IsCursorEnabled() const
    {
        return m_CursorEnabled;
    }
}  // namespace gce