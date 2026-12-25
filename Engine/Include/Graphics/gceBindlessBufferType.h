#pragma once

#include <cstdint>

namespace gce
{
    // Identifies which bindless buffer table a GpuBuffer's handle was allocated from.
    enum class BindlessBufferType : uint8_t
    {
        None,
        Storage,
        Uniform
    };
}  // namespace gce
