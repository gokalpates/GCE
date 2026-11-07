#pragma once

#include <optional>
#include <functional>

#include "Core/gceSimulationState.h"

namespace gce
{
    class SimulationStateService
    {
        public:
            SimulationStateService();

            void Commit();

            SimulationState GetCurrentState() const;
            bool ScheduleStateSwitch(SimulationState state);

            void SetStateSwitchHooks(std::function<void(SimulationState)> onStateEnter,
                                     std::function<void(SimulationState)> onStateExit);

        private:
            bool IsTransitionValid(SimulationState from, SimulationState to) const;

            SimulationState m_CurrentState;
            std::optional<SimulationState> m_NextState;

            std::function<void(SimulationState)> m_OnStateEnter;
            std::function<void(SimulationState)> m_OnStateExit;
    };
}  // namespace gce