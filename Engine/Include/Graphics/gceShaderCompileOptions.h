#pragma once

#include "Graphics/gceShaderLanguage.h"
#include "Graphics/gceShaderStage.h"

namespace gce
{
    struct ShaderCompileOptions
    {
            ShaderLanguage m_Language = ShaderLanguage::Glsl;
            ShaderStage m_Stage = ShaderStage::Vertex;
            bool m_Optimize = false;
    };
}  // namespace gce