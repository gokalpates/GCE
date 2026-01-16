#pragma once

#include <type_traits>

namespace gce
{
    enum class SimulationState : uint8_t
    {
        Idle = 1 << 0,
        Running = 1 << 1
    };

    constexpr SimulationState operator|(SimulationState lhs, SimulationState rhs) noexcept
    {
        using T = std::underlying_type_t<SimulationState>;
        return static_cast<SimulationState>(static_cast<T>(lhs) | static_cast<T>(rhs));
    }

    constexpr bool operator&(SimulationState lhs, SimulationState rhs) noexcept
    {
        using T = std::underlying_type_t<SimulationState>;
        return (static_cast<T>(lhs) & static_cast<T>(rhs)) != 0;
    }
}  // namespace gce