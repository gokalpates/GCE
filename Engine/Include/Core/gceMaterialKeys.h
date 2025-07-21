#pragma once

namespace gce
{
    namespace MaterialKeys
    {
        // Common texture keys
        inline constexpr const char* BaseColorMap = "BaseColorMap";
        inline constexpr const char* NormalMap = "NormalMap";
        inline constexpr const char* RoughnessMap = "RoughnessMap";
        inline constexpr const char* MetallicMap = "MetallicMap";
        inline constexpr const char* AOMap = "AmbientOcclusionMap";
        inline constexpr const char* EmissiveMap = "EmissiveMap";

        // Common scalar or property keys
        inline constexpr const char* BaseColorValue = "BaseColorValue";
        inline constexpr const char* RoughnessValue = "RoughnessValue";
        inline constexpr const char* MetallicValue = "MetallicValue";
        inline constexpr const char* Tiling = "Tiling";
        inline constexpr const char* Offset = "Offset";
    }  // namespace MaterialKeys
}  // namespace gce