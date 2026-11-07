#include "Core/gceSimulationStateService.h"

namespace gce
{
    SimulationStateService::SimulationStateService() : m_CurrentState(SimulationState::Idle)
    {
    }

    void SimulationStateService::Commit()
    {
        if (!m_NextState)
        {
            return;
        }

        if (m_OnStateExit)
        {
            m_OnStateExit(m_CurrentState);
        }

        m_CurrentState = m_NextState.value();
        m_NextState.reset();

        if (m_OnStateEnter)
        {
            m_OnStateEnter(m_CurrentState);
        }
    }

    SimulationState SimulationStateService::GetCurrentState() const
    {
        return m_CurrentState;
    }

    bool SimulationStateService::ScheduleStateSwitch(SimulationState state)
    {
        if (!IsTransitionValid(m_CurrentState, state))
        {
            return false;
        }

        m_NextState = state;
        return true;
    }

    void SimulationStateService::SetStateSwitchHooks(std::function<void(SimulationState)> onStateEnter,
                                                     std::function<void(SimulationState)> onStateExit)
    {
        m_OnStateEnter = std::move(onStateEnter);
        m_OnStateExit = std::move(onStateExit);
    }

    bool SimulationStateService::IsTransitionValid(SimulationState from, SimulationState to) const
    {
        switch (from)
        {
            case SimulationState::Idle:
                return to == SimulationState::Running;
            case SimulationState::Running:
                return to == SimulationState::Idle;
        }
        return false;
    }
}  // namespace gce