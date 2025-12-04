#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class MousePicking : public ISystem
    {
        public:
            MousePicking(Services& services);

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            SceneService& m_SceneService;
            StateService& m_StateService;
            InputService& m_InputService;

            bool m_WasMouseLeftDown;
    };
}  // namespace gce