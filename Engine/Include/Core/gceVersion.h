#pragma once

#include <cstdint>

namespace gce
{
    namespace Version
    {
        inline constexpr uint32_t Major = GCE_VERSION_MAJOR;
        inline constexpr uint32_t Minor = GCE_VERSION_MINOR;
        inline constexpr uint32_t Patch = GCE_VERSION_PATCH;
    }  // namespace version
}  // namespace gce