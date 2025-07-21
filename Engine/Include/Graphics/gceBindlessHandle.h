#pragma once

#include <cstdint>
#include <limits>

namespace gce
{
    enum class BindlessHandle : uint32_t
    {
        Invalid = std::numeric_limits<uint32_t>::max()
    };
}