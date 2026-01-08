#pragma once

namespace gce
{
    enum class PixelFormat
    {
        Unknown = 0,

        R8_Unorm,
        R8_Snorm,
        R8_Uint,
        R8_Sint,
        R8_Srgb,
        R16_Unorm,
        R16_Snorm,
        R16_Uint,
        R16_Sint,
        R16_Float,
        R32_Uint,
        R32_Sint,
        R32_Float,

        Rg8_Unorm,
        Rg8_Snorm,
        Rg8_Uint,
        Rg8_Sint,
        Rg8_Srgb,
        Rg16_Unorm,
        Rg16_Snorm,
        Rg16_Uint,
        Rg16_Sint,
        Rg16_Float,
        Rg32_Uint,
        Rg32_Sint,
        Rg32_Float,

        Rgba8_Unorm,
        Rgba8_Snorm,
        Rgba8_Uint,
        Rgba8_Sint,
        Rgba8_Srgb,
        Rgba16_Unorm,
        Rgba16_Snorm,
        Rgba16_Uint,
        Rgba16_Sint,
        Rgba16_Float,
        Rgba32_Uint,
        Rgba32_Sint,
        Rgba32_Float
    };
}