#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class SimulationExitSystem : public ISystem
    {
        public:
            SimulationExitSystem(Services& services);
            ~SimulationExitSystem() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            InputService& m_InputService;
            SimulationStateService& m_SimulationStateService;
    };
}  // namespace gce