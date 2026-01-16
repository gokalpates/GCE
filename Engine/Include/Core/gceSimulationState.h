#pragma once

namespace gce
{
    enum class SimulationState
    {
        Idle = 1 << 0,
        Running = 1 << 1
    };

    inline SimulationState operator|(SimulationState lhs, SimulationState rhs)
    {
        return static_cast<SimulationState>(static_cast<int>(lhs) | static_cast<int>(rhs));
    }

    inline bool operator&(SimulationState lhs, SimulationState rhs)
    {
        return static_cast<int>(lhs) & static_cast<int>(rhs);
    }
}  // namespace gce