#pragma once

#include <memory>

#include "Core/gceISystem.h"
#include "Core/gceSimulationState.h"

namespace gce
{
    struct SystemEntry
    {
            SystemEntry() : m_ExecutionStates(SimulationState::Idle | SimulationState::Running)
            {
            }

            std::unique_ptr<ISystem> m_System;
            SimulationState m_ExecutionStates;
    };
}  // namespace gce