#pragma once

#include <cstdint>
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
        using UT = std::underlying_type_t<SimulationState>;
        return static_cast<SimulationState>(static_cast<UT>(lhs) | static_cast<UT>(rhs));
    }

    constexpr bool operator&(SimulationState lhs, SimulationState rhs) noexcept
    {
        using UT = std::underlying_type_t<SimulationState>;
        return (static_cast<UT>(lhs) & static_cast<UT>(rhs)) != 0;
    }
}  // namespace gce