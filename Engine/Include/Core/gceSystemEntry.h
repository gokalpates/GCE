#pragma once

#include <memory>

#include "Core/gceISystem.h"
#include "Core/gceSimulationState.h"

namespace gce
{
    struct SystemEntry
    {
            SystemEntry(std::unique_ptr<ISystem> system, SimulationState executionStates)
                : m_System(std::move(system)), m_ExecutionStates(executionStates)
            {
            }

            std::unique_ptr<ISystem> m_System;
            gce::SimulationState m_ExecutionStates;
    };
}  // namespace gce