#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class DockSpace : public ISystem
    {
        public:
            DockSpace(Services& services);

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
    };
}  // namespace gce