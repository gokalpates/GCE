#include "Core/gceInputService.h"

namespace gce
{
    InputService::InputService(WindowService& windowService)
        : m_WindowService(windowService), m_Window(nullptr), m_CursorEnabled(true)
    {
    }

    void InputService::Initialize()
    {
        m_Window = m_WindowService.GetWindow();
    }

    void InputService::PollEvents()
    {
        glfwPollEvents();
    }

    bool InputService::IsKeyPressed(int keyCode) const
    {
        return glfwGetKey(m_Window, keyCode) == GLFW_PRESS;
    }

    bool InputService::IsKeyReleased(int keyCode) const
    {
        return glfwGetKey(m_Window, keyCode) == GLFW_RELEASE;
    }

    bool InputService::IsMouseButtonPressed(int buttonCode) const
    {
        return glfwGetMouseButton(m_Window, buttonCode) == GLFW_PRESS;
    }

    bool InputService::IsMouseButtonReleased(int buttonCode) const
    {
        return glfwGetMouseButton(m_Window, buttonCode) == GLFW_RELEASE;
    }

    void InputService::EnableCursor()
    {
        glfwSetInputMode(m_Window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        m_CursorEnabled = true;
    }

    void InputService::DisableCursor()
    {
        glfwSetInputMode(m_Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        m_CursorEnabled = false;
    }

    bool InputService::IsCursorEnabled() const
    {
        return m_CursorEnabled;
    }

    glm::dvec2 InputService::GetMousePosition() const
    {
        double xPosition = 0.0, yPosition = 0.0;
        glfwGetCursorPos(m_Window, &xPosition, &yPosition);

        return glm::dvec2(xPosition, yPosition);
    }
}  // namespace gce