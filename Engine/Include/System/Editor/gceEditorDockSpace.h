#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class EditorDockSpace : public ISystem
    {
        public:
            EditorDockSpace(Services& services);

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
    };
}  // namespace gce