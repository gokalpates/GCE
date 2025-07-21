#pragma once

#include <glm/vec2.hpp>

#include "Core/gceWindowService.h"

namespace gce
{
    class InputService
    {
        public:
            InputService(WindowService& windowService);

            void Initialize();
            
            void PollEvents();
            bool IsKeyPressed(int keyCode) const;
            bool IsKeyReleased(int keyCode) const;
            bool IsMouseButtonPressed(int buttonCode) const;
            bool IsMouseButtonReleased(int buttonCode) const;
            void EnableCursor();
            void DisableCursor();
            bool IsCursorEnabled() const;
            glm::dvec2 GetMousePosition() const;

        private:
            WindowService& m_WindowService;

            GLFWwindow* m_Window;
            bool m_CursorEnabled;
    };
}  // namespace gce