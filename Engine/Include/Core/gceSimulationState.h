#pragma once

namespace gce
{
    enum class SimulationState
    {
        Idle,
        Initialize,
        Execute,
        Shutdown,
    };
}  // namespace gce