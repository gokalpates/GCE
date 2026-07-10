#include "Graphics/gceShaderService.h"

#include <glslang/Public/ShaderLang.h>
#include <SPIRV/GlslangToSpv.h>
#include <spirv-tools/libspirv.hpp>
#include <spirv-tools/optimizer.hpp>

#include "Core/gceException.h"

namespace gce
{
    namespace
    {
        glslang::EShSource ToGlslangShaderLanguage(ShaderLanguage language)
        {
            switch (language)
            {
                case ShaderLanguage::Hlsl:
                    return glslang::EShSourceHlsl;
                case ShaderLanguage::Glsl:
                default:
                    return glslang::EShSourceGlsl;
            }
        }

        EShLanguage ToGlslangShaderStage(ShaderStage stage)
        {
            switch (stage)
            {
                case ShaderStage::Fragment:
                    return EShLangFragment;
                case ShaderStage::Geometry:
                    return EShLangGeometry;
                case ShaderStage::Vertex:
                default:
                    return EShLangVertex;
            }
        }

        void GetDefaultBuiltInResource(TBuiltInResource& builtInResources)
        {
            builtInResources = {/* .MaxLights = */ 32,
                                /* .MaxClipPlanes = */ 6,
                                /* .MaxTextureUnits = */ 32,
                                /* .MaxTextureCoords = */ 32,
                                /* .MaxVertexAttribs = */ 64,
                                /* .MaxVertexUniformComponents = */ 4096,
                                /* .MaxVaryingFloats = */ 64,
                                /* .MaxVertexTextureImageUnits = */ 32,
                                /* .MaxCombinedTextureImageUnits = */ 80,
                                /* .MaxTextureImageUnits = */ 32,
                                /* .MaxFragmentUniformComponents = */ 4096,
                                /* .MaxDrawBuffers = */ 32,
                                /* .MaxVertexUniformVectors = */ 128,
                                /* .MaxVaryingVectors = */ 8,
                                /* .MaxFragmentUniformVectors = */ 16,
                                /* .MaxVertexOutputVectors = */ 16,
                                /* .MaxFragmentInputVectors = */ 15,
                                /* .MinProgramTexelOffset = */ -8,
                                /* .MaxProgramTexelOffset = */ 7,
                                /* .MaxClipDistances = */ 8,
                                /* .MaxComputeWorkGroupCountX = */ 65535,
                                /* .MaxComputeWorkGroupCountY = */ 65535,
                                /* .MaxComputeWorkGroupCountZ = */ 65535,
                                /* .MaxComputeWorkGroupSizeX = */ 1024,
                                /* .MaxComputeWorkGroupSizeY = */ 1024,
                                /* .MaxComputeWorkGroupSizeZ = */ 64,
                                /* .MaxComputeUniformComponents = */ 1024,
                                /* .MaxComputeTextureImageUnits = */ 16,
                                /* .MaxComputeImageUniforms = */ 8,
                                /* .MaxComputeAtomicCounters = */ 8,
                                /* .MaxComputeAtomicCounterBuffers = */ 1,
                                /* .MaxVaryingComponents = */ 60,
                                /* .MaxVertexOutputComponents = */ 64,
                                /* .MaxGeometryInputComponents = */ 64,
                                /* .MaxGeometryOutputComponents = */ 128,
                                /* .MaxFragmentInputComponents = */ 128,
                                /* .MaxImageUnits = */ 8,
                                /* .MaxCombinedImageUnitsAndFragmentOutputs = */ 8,
                                /* .MaxCombinedShaderOutputResources = */ 8,
                                /* .MaxImageSamples = */ 0,
                                /* .MaxVertexImageUniforms = */ 0,
                                /* .MaxTessControlImageUniforms = */ 0,
                                /* .MaxTessEvaluationImageUniforms = */ 0,
                                /* .MaxGeometryImageUniforms = */ 0,
                                /* .MaxFragmentImageUniforms = */ 8,
                                /* .MaxCombinedImageUniforms = */ 8,
                                /* .MaxGeometryTextureImageUnits = */ 16,
                                /* .MaxGeometryOutputVertices = */ 256,
                                /* .MaxGeometryTotalOutputComponents = */ 1024,
                                /* .MaxGeometryUniformComponents = */ 1024,
                                /* .MaxGeometryVaryingComponents = */ 64,
                                /* .MaxTessControlInputComponents = */ 128,
                                /* .MaxTessControlOutputComponents = */ 128,
                                /* .MaxTessControlTextureImageUnits = */ 16,
                                /* .MaxTessControlUniformComponents = */ 1024,
                                /* .MaxTessControlTotalOutputComponents = */ 4096,
                                /* .MaxTessEvaluationInputComponents = */ 128,
                                /* .MaxTessEvaluationOutputComponents = */ 128,
                                /* .MaxTessEvaluationTextureImageUnits = */ 16,
                                /* .MaxTessEvaluationUniformComponents = */ 1024,
                                /* .MaxTessPatchComponents = */ 120,
                                /* .MaxPatchVertices = */ 32,
                                /* .MaxTessGenLevel = */ 64,
                                /* .MaxViewports = */ 16,
                                /* .MaxVertexAtomicCounters = */ 0,
                                /* .MaxTessControlAtomicCounters = */ 0,
                                /* .MaxTessEvaluationAtomicCounters = */ 0,
                                /* .MaxGeometryAtomicCounters = */ 0,
                                /* .MaxFragmentAtomicCounters = */ 8,
                                /* .MaxCombinedAtomicCounters = */ 8,
                                /* .MaxAtomicCounterBindings = */ 1,
                                /* .MaxVertexAtomicCounterBuffers = */ 0,
                                /* .MaxTessControlAtomicCounterBuffers = */ 0,
                                /* .MaxTessEvaluationAtomicCounterBuffers = */ 0,
                                /* .MaxGeometryAtomicCounterBuffers = */ 0,
                                /* .MaxFragmentAtomicCounterBuffers = */ 1,
                                /* .MaxCombinedAtomicCounterBuffers = */ 1,
                                /* .MaxAtomicCounterBufferSize = */ 16384,
                                /* .MaxTransformFeedbackBuffers = */ 4,
                                /* .MaxTransformFeedbackInterleavedComponents = */ 64,
                                /* .MaxCullDistances = */ 8,
                                /* .MaxCombinedClipAndCullDistances = */ 8,
                                /* .MaxSamples = */ 4,
                                /* .maxMeshOutputVerticesNV = */ 256,
                                /* .maxMeshOutputPrimitivesNV = */ 512,
                                /* .maxMeshWorkGroupSizeX_NV = */ 32,
                                /* .maxMeshWorkGroupSizeY_NV = */ 1,
                                /* .maxMeshWorkGroupSizeZ_NV = */ 1,
                                /* .maxTaskWorkGroupSizeX_NV = */ 32,
                                /* .maxTaskWorkGroupSizeY_NV = */ 1,
                                /* .maxTaskWorkGroupSizeZ_NV = */ 1,
                                /* .maxMeshViewCountNV = */ 4,
                                /* .maxMeshOutputVerticesEXT = */ 256,
                                /* .maxMeshOutputPrimitivesEXT = */ 256,
                                /* .maxMeshWorkGroupSizeX_EXT = */ 128,
                                /* .maxMeshWorkGroupSizeY_EXT = */ 128,
                                /* .maxMeshWorkGroupSizeZ_EXT = */ 128,
                                /* .maxTaskWorkGroupSizeX_EXT = */ 128,
                                /* .maxTaskWorkGroupSizeY_EXT = */ 128,
                                /* .maxTaskWorkGroupSizeZ_EXT = */ 128,
                                /* .maxMeshViewCountEXT = */ 4,
                                /* .maxDualSourceDrawBuffersEXT = */ 1,

                                /* .limits = */
                                {
                                    /* .nonInductiveForLoops = */ 1,
                                    /* .whileLoops = */ 1,
                                    /* .doWhileLoops = */ 1,
                                    /* .generalUniformIndexing = */ 1,
                                    /* .generalAttributeMatrixVectorIndexing = */ 1,
                                    /* .generalVaryingIndexing = */ 1,
                                    /* .generalSamplerIndexing = */ 1,
                                    /* .generalVariableIndexing = */ 1,
                                    /* .generalConstantMatrixVectorIndexing = */ 1,
                                }};
        }
    }  // namespace

    ShaderService::ShaderService(LoggerService& loggerService)
        : m_LoggerService(loggerService), m_IsCompilingSessionActive(false)
    {
    }

    void ShaderService::Initialize()
    {
        BeginCompilingSession();
    }

    void gce::ShaderService::Shutdown()
    {
        EndCompilingSession();
    }

    bool ShaderService::CompileShader(const std::string& source,
                                      std::vector<uint32_t>& binary,
                                      const ShaderCompileOptions& compileOptions)
    {
        if (!IsCompilingSessionActive())
        {
            m_LoggerService.Warning(
                "Called CompileShader without starting shader compiling session. Automatically starting shader compiling "
                "session.");
            BeginCompilingSession();
        }

        const auto shaderLanguage = ToGlslangShaderLanguage(compileOptions.m_Language);
        const auto shaderStage = ToGlslangShaderStage(compileOptions.m_Stage);
        const auto shaderDebugCompilation = !compileOptions.m_Optimize;

        const char* shaderStageStrings[] = {source.c_str()};

        glslang::TShader shader(shaderStage);
        shader.setStrings(shaderStageStrings, 1);

        constexpr int glslVersion = 460;
        shader.setEnvInput(shaderLanguage, shaderStage, glslang::EShClientVulkan, glslVersion);
        shader.setEnvClient(glslang::EShClientVulkan, glslang::EShTargetVulkan_1_3);
        shader.setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_6);
        shader.setDebugInfo(shaderDebugCompilation);

        EShMessages messages = static_cast<EShMessages>(EShMsgDefault);
        glslang::SpvOptions options;
        if (shaderDebugCompilation)
        {
            messages = static_cast<EShMessages>(EShMsgDefault | EShMsgVulkanRules | EShMsgSpvRules | EShOptNone |
                                                EShMsgDebugInfo | EShMsgBuiltinSymbolTable);

            options.generateDebugInfo = true;
            options.emitNonSemanticShaderDebugInfo = true;
            options.emitNonSemanticShaderDebugSource = true;
        }

        TBuiltInResource builtInResource = {};
        GetDefaultBuiltInResource(builtInResource);

        if (!shader.parse(&builtInResource, glslVersion, false, messages))
        {
            m_LoggerService.Warning("Could not parse shader: {}", shader.getInfoLog());
            return false;
        }

        glslang::TProgram program;
        program.addShader(&shader);

        if (!program.link(messages))
        {
            m_LoggerService.Warning("Shader linking failed: {}", program.getInfoLog());
            return false;
        }

        glslang::GlslangToSpv(*program.getIntermediate(shaderStage), binary, &options);

        if (compileOptions.m_Optimize)
        {
            std::vector<uint32_t> optimizedBinary;
            if (!OptimizeBinary(binary, optimizedBinary))
            {
                return false;
            }

            binary = std::move(optimizedBinary);
        }

        return true;
    }

    void ShaderService::BeginCompilingSession()
    {
        if (!IsCompilingSessionActive())
        {
            glslang::InitializeProcess();
            m_IsCompilingSessionActive = true;
        }
    }

    void ShaderService::EndCompilingSession()
    {
        if (IsCompilingSessionActive())
        {
            glslang::FinalizeProcess();
            m_IsCompilingSessionActive = false;
        }
    }

    bool ShaderService::IsCompilingSessionActive() const
    {
        return m_IsCompilingSessionActive;
    }

    bool ShaderService::OptimizeBinary(const std::vector<uint32_t>& binary, std::vector<uint32_t>& optimizedBinary)
    {
        spvtools::Optimizer optimizer(SPV_ENV_VULKAN_1_3);
        optimizer.RegisterPerformancePasses();
        optimizer.RegisterPass(spvtools::CreateStripDebugInfoPass());
        optimizer.RegisterPass(spvtools::CreateStripNonSemanticInfoPass());
        optimizer.RegisterPass(spvtools::CreateStripReflectInfoPass());

        optimizer.SetMessageConsumer(
            [this](spv_message_level_t level, const char*, const spv_position_t& position, const char* message)
            {
                switch (level)
                {
                    case SPV_MSG_FATAL:
                        m_LoggerService.Info("Shader optimizer FATAL at ({}, {}): {}", position.index, position.line, message);
                        break;

                    case SPV_MSG_INTERNAL_ERROR:
                        m_LoggerService.Info("Shader optimizer INTERNAL ERROR at ({}, {}): {}", position.index, position.line,
                                             message);
                        break;

                    case SPV_MSG_ERROR:
                        m_LoggerService.Info("Shader optimizer ERROR at ({}, {}): {}", position.index, position.line, message);
                        break;

                    case SPV_MSG_WARNING:
                        m_LoggerService.Info("Shader optimizer WARNING at ({}, {}): {}", position.index, position.line,
                                             message);
                        break;

                    case SPV_MSG_INFO:
                        m_LoggerService.Info("Shader optimizer INFO at ({}, {}): {}", position.index, position.line, message);
                        break;

                    case SPV_MSG_DEBUG:
                        m_LoggerService.Info("Shader optimizer DEBUG at ({}, {}): {}", position.index, position.line, message);
                        break;

                    default:
                        m_LoggerService.Info("Shader optimizer UNKNOWN message level at ({}, {}): {}", position.index,
                                             position.line, message);
                        break;
                }
            });

        if (!optimizer.Run(binary.data(), binary.size(), &optimizedBinary))
        {
            m_LoggerService.Warning("Shader optimization failed.");
            return false;
        }

        return true;
    }

}  // namespace gce