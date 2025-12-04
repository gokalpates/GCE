#pragma once

#include <cstdint>

namespace gce
{
    enum class StateType : uint8_t
    {
        Bool,
        Uint32,
        Float32
    };
}  // namespace gce