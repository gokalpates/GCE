#pragma once

#include <memory>

#include "Core/gceISystem.h"
#include "Core/gceSimulationState.h"

namespace gce
{
    struct SystemEntry
    {
            gce::SimulationState m_ExecutionStates;
            std::unique_ptr<ISystem> m_System;
    };
}  // namespace gce