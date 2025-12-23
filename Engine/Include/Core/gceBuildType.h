#pragma once

namespace gce
{
    namespace BuildType
    {
        inline constexpr bool IsDebug = (GCE_BUILD_TYPE_DEBUG == 1);
        inline constexpr bool IsRelease = (GCE_BUILD_TYPE_RELEASE == 1);
        inline constexpr bool IsUnknown = (GCE_BUILD_TYPE_UNKNOWN == 1);
    }  // namespace BuildType
}  // namespace gce