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
            inline glm::vec3 ToGlmVec3(const aiVector3D& input)
            {
                return glm::vec3(input.x, input.y, input.z);
            }

            inline glm::vec4 ToGlmVec4(const aiColor4D& input)
            {
                return glm::vec4(input.r, input.g, input.b, input.a);
            }
        }  // namespace utils
    }      // namespace core
}  // namespace gce