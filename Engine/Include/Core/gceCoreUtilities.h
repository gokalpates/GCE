#pragma once

#include <filesystem>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <im3d.h>
#include <assimp/vector3.h>
#include <assimp/color4.h>

namespace gce
{
    namespace core
    {
        namespace utils
        {
            inline Im3d::Mat4 ToIm3dMat4(const glm::mat4& input)
            {
                Im3d::Mat4 result;
                std::memcpy(result.m, glm::value_ptr(input), sizeof(float) * 16);
                return result;
            }

            inline glm::mat4 ToGlmMat4(const Im3d::Mat4& input)
            {
                glm::mat4 result;
                std::memcpy(glm::value_ptr(result), input.m, sizeof(float) * 16);
                return result;
            }

            inline glm::vec3 ToGlmVec3(const aiVector3D& input)
            {
                return glm::vec3(input.x, input.y, input.z);
            }

            inline glm::vec4 ToGlmVec4(const aiColor4D& input)
            {
                return glm::vec4(input.r, input.g, input.b, input.a);
            }

            inline bool IsSubPath(const std::filesystem::path& basePath, const std::filesystem::path& subPath)
            {
                auto normalizedBase = std::filesystem::weakly_canonical(basePath);
                auto normalizedSub = std::filesystem::weakly_canonical(subPath);

                auto mismatchPair =
                    std::mismatch(normalizedBase.begin(), normalizedBase.end(), normalizedSub.begin(), normalizedSub.end());

                return mismatchPair.first == normalizedBase.end();
            }
        }  // namespace utils
    }  // namespace core
}  // namespace gce