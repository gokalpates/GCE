#pragma once

#include "Core/gceISystem.h"

namespace gce
{
    class EditorDockSpace : public ISystem
    {
        public:
            void Initialize() override;
            void Update() override;
            void Shutdown() override;
    };
}  // namespace gce