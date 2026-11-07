#include "System/Common/gceSimulationExitSystem.h"

namespace gce
{
    SimulationExitSystem::SimulationExitSystem(Services& services)
        : m_InputService(services.GetInputService()), m_SimulationStateService(services.GetSimulationStateService())
    {
    }

    SimulationExitSystem::~SimulationExitSystem()
    {
    }

    void SimulationExitSystem::Initialize()
    {
    }

    void SimulationExitSystem::Update()
    {
        if (m_InputService.IsKeyPressed(SDL_SCANCODE_LCTRL) && m_InputService.IsKeyPressed(SDL_SCANCODE_X))
        {
            m_SimulationStateService.ScheduleStateSwitch(SimulationState::Idle);
        }
    }

    void SimulationExitSystem::Shutdown()
    {
    }
}  // namespace gce