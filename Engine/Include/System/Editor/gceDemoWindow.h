#pragma once

#include "Core/gceISystem.h"

namespace gce
{
    class DemoWindow : public ISystem
    {
        public:
            explicit DemoWindow();
            ~DemoWindow() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;
    };
}  // namespace gce