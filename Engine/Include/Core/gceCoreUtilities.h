#pragma once

#include <filesystem>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <im3d.h>
#include <assimp/vector3.h>
#include <assimp/color4.h>

#include "Core/gcePixelFormat.h"

namespace gce
{
    namespace core
    {
        namespace utils
        {
            inline glm::vec3 ToGlmVec3(const aiVector3D& input)
            {
                return glm::vec3(input.x, input.y, input.z);
            }

            inline glm::vec4 ToGlmVec4(const aiColor4D& input)
            {
                return glm::vec4(input.r, input.g, input.b, input.a);
            }

            inline constexpr uint32_t GetPixelSizeInBytes(PixelFormat pixelFormat)
            {
                switch (pixelFormat)
                {
                    case PixelFormat::R8_Unorm:
                    case PixelFormat::R8_Snorm:
                    case PixelFormat::R8_Uint:
                    case PixelFormat::R8_Sint:
                    case PixelFormat::R8_Srgb:
                        return 1u;

                    case PixelFormat::R16_Unorm:
                    case PixelFormat::R16_Snorm:
                    case PixelFormat::R16_Uint:
                    case PixelFormat::R16_Sint:
                    case PixelFormat::R16_Float:
                        return 2u;

                    case PixelFormat::R32_Uint:
                    case PixelFormat::R32_Sint:
                    case PixelFormat::R32_Float:
                        return 4u;

                    case PixelFormat::Rg8_Unorm:
                    case PixelFormat::Rg8_Snorm:
                    case PixelFormat::Rg8_Uint:
                    case PixelFormat::Rg8_Sint:
                    case PixelFormat::Rg8_Srgb:
                        return 2u;

                    case PixelFormat::Rg16_Unorm:
                    case PixelFormat::Rg16_Snorm:
                    case PixelFormat::Rg16_Uint:
                    case PixelFormat::Rg16_Sint:
                    case PixelFormat::Rg16_Float:
                        return 4u;

                    case PixelFormat::Rg32_Uint:
                    case PixelFormat::Rg32_Sint:
                    case PixelFormat::Rg32_Float:
                        return 8u;

                    case PixelFormat::Rgba8_Unorm:
                    case PixelFormat::Rgba8_Snorm:
                    case PixelFormat::Rgba8_Uint:
                    case PixelFormat::Rgba8_Sint:
                    case PixelFormat::Rgba8_Srgb:
                        return 4u;

                    case PixelFormat::Rgba16_Unorm:
                    case PixelFormat::Rgba16_Snorm:
                    case PixelFormat::Rgba16_Uint:
                    case PixelFormat::Rgba16_Sint:
                    case PixelFormat::Rgba16_Float:
                        return 8u;

                    case PixelFormat::Rgba32_Uint:
                    case PixelFormat::Rgba32_Sint:
                    case PixelFormat::Rgba32_Float:
                        return 16u;

                    case PixelFormat::Unknown:
                    default:
                        return 0u;
                }
            }

            inline constexpr uint32_t GetChannelCount(PixelFormat pixelFormat)
            {
                switch (pixelFormat)
                {
                    case PixelFormat::R8_Unorm:
                    case PixelFormat::R8_Snorm:
                    case PixelFormat::R8_Uint:
                    case PixelFormat::R8_Sint:
                    case PixelFormat::R8_Srgb:
                    case PixelFormat::R16_Unorm:
                    case PixelFormat::R16_Snorm:
                    case PixelFormat::R16_Uint:
                    case PixelFormat::R16_Sint:
                    case PixelFormat::R16_Float:
                    case PixelFormat::R32_Uint:
                    case PixelFormat::R32_Sint:
                    case PixelFormat::R32_Float:
                        return 1u;

                    case PixelFormat::Rg8_Unorm:
                    case PixelFormat::Rg8_Snorm:
                    case PixelFormat::Rg8_Uint:
                    case PixelFormat::Rg8_Sint:
                    case PixelFormat::Rg8_Srgb:
                    case PixelFormat::Rg16_Unorm:
                    case PixelFormat::Rg16_Snorm:
                    case PixelFormat::Rg16_Uint:
                    case PixelFormat::Rg16_Sint:
                    case PixelFormat::Rg16_Float:
                    case PixelFormat::Rg32_Uint:
                    case PixelFormat::Rg32_Sint:
                    case PixelFormat::Rg32_Float:
                        return 2u;

                    case PixelFormat::Rgba8_Unorm:
                    case PixelFormat::Rgba8_Snorm:
                    case PixelFormat::Rgba8_Uint:
                    case PixelFormat::Rgba8_Sint:
                    case PixelFormat::Rgba8_Srgb:
                    case PixelFormat::Rgba16_Unorm:
                    case PixelFormat::Rgba16_Snorm:
                    case PixelFormat::Rgba16_Uint:
                    case PixelFormat::Rgba16_Sint:
                    case PixelFormat::Rgba16_Float:
                    case PixelFormat::Rgba32_Uint:
                    case PixelFormat::Rgba32_Sint:
                    case PixelFormat::Rgba32_Float:
                        return 4u;

                    case PixelFormat::Unknown:
                    default:
                        return 0u;
                }
            }
        }  // namespace utils
    }      // namespace core
}  // namespace gce