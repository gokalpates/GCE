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
            
            bool IsKeyPressed(int scanCode) const;
            bool IsKeyReleased(int scanCode) const;
            glm::vec2 GetMousePosition() const;
            glm::vec2 GetMouseDelta() const;
            bool IsMouseButtonPressed(int buttonCode) const;
            bool IsMouseButtonReleased(int buttonCode) const;
            void EnableCursor();
            void DisableCursor();
            bool IsCursorEnabled() const;

        private:
            WindowService& m_WindowService;

            const bool* m_KeyboardState;
            bool m_CursorEnabled;
    };
}  // namespace gce