#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class MainMenuBar : public ISystem
    {
        public:
            MainMenuBar(gce::Services& services);
            ~MainMenuBar() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
    };
}  // namespace gce
