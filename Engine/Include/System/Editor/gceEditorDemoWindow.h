#pragma once

#include "Core/gceISystem.h"

namespace gce
{
    class EditorDemoWindow : public ISystem
    {
        public:
            explicit EditorDemoWindow();
            ~EditorDemoWindow() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;
    };
}  // namespace gce