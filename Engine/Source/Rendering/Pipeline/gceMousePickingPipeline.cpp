#include "Rendering/Pipeline/gceMousePickingPipeline.h"

#include <glm/gtc/matrix_transform.hpp>

#include "Core/gceException.h"
#include "Core/gceStateKeys.h"
#include "Core/gceBuildType.h"
#include "Graphics/gceGraphicsPipelineBuilder.h"
#include "Scene/Component/gceViewRelativeTransformComponent.h"
#include "Scene/Component/gceMeshComponent.h"

namespace gce
{
    struct PickingUniformBuffer
    {
            glm::mat4 m_Pick;
    };

    struct PushConstantData
    {
            glm::mat4 m_Model;
            uint32_t m_Identifier;
            uint32_t m_PickingUniformBufferIndex;
    };

    MousePickingPipeline::MousePickingPipeline(Services& services)
        : m_GraphicsService(services.GetGraphicsService()),
          m_ShaderService(services.GetShaderService()),
          m_PathService(services.GetPathService()),
          m_CameraService(services.GetCameraService()),
          m_SceneService(services.GetSceneService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_InputService(services.GetInputService()),
          m_StateService(services.GetStateService()),
          m_PipelineLayout(VK_NULL_HANDLE),
          m_Pipeline(VK_NULL_HANDLE)
    {
    }

    void MousePickingPipeline::Initialize(uint32_t framesInFlightCount)
    {
        CreatePipelineLayout();
        CreatePipeline();
        CreateUniformBuffers(framesInFlightCount);
        CreateReadbackBuffers(framesInFlightCount);

        RegisterState();
    }

    void MousePickingPipeline::Shutdown()
    {
        DestroyReadbackBuffers();
        DestroyUniformBuffers();
        DestroyPipeline();
        DestroyPipelineLayout();
    }

    void MousePickingPipeline::Draw(const VkCommandBuffer& commandBuffer, uint32_t currentFrame)
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto& registry = activeScene.GetRegistry();

        auto view = registry.view<MeshComponent, ViewRelativeTransformComponent>();
        if (view.begin() == view.end())
        {
            return;
        }

        m_GraphicsService.BeginCommandLabel(commandBuffer, "Mouse Picking Pipeline", glm::vec4(1.f, 0.35f, 0.75f, 1.f));

        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_Pipeline);

        auto bindlessDescriptorSet = m_GraphicsService.GetBindlessDescriptorSet();
        vkCmdBindDescriptorSets(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_PipelineLayout, 0u, 1u,
                                &bindlessDescriptorSet, 0u, nullptr);

        UpdatePickingUniformBuffers(currentFrame);

        const VkDeviceSize offset = 0ull;
        for (auto [entity, meshComponet, viewRelativeTransformComponent] : view.each())
        {
            for (size_t i = 0; i < meshComponet.m_Meshes.size(); i++)
            {
                auto& gpuMesh = m_ResourceManagerService.GetGpuMesh(meshComponet.m_Meshes[i].m_Name).Get();

                vkCmdBindVertexBuffers(commandBuffer, 0u, 1u, &gpuMesh.m_VertexBuffer.m_Buffer, &offset);
                vkCmdBindIndexBuffer(commandBuffer, gpuMesh.m_IndexBuffer.m_Buffer, offset, VK_INDEX_TYPE_UINT32);

                PushConstantData pushConstantData{};
                pushConstantData.m_Model = viewRelativeTransformComponent.m_ViewRelativeTransform;
                pushConstantData.m_Identifier = static_cast<uint32_t>(entity);
                pushConstantData.m_PickingUniformBufferIndex =
                    static_cast<uint32_t>(m_PickingUniformBuffers[currentFrame].m_Handle);

                vkCmdPushConstants(commandBuffer, m_PipelineLayout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                                   0u, sizeof(PushConstantData), &pushConstantData);

                vkCmdDrawIndexed(commandBuffer, gpuMesh.m_IndexCount, 1u, 0u, 0, 0u);
            }
        }

        m_GraphicsService.EndCommandLabel(commandBuffer);
    }

    void MousePickingPipeline::Readback(const VkCommandBuffer& commandBuffer,
                                        const GpuImage& srcAttachment,
                                        uint32_t currentFrame)
    {
        auto& readbackBuffer = m_PickingReadbackBuffers[currentFrame];

        // CPU can safely read the current frame's readback buffer once the GPU has finished this frame (fence signaled).
        // In multi-frame-in-flight setups, value read correspond to a frame that finished framesInFlight frames earlier.
        const uint32_t* mappedData = reinterpret_cast<const uint32_t*>(readbackBuffer.m_AllocationInfo.pMappedData);
        m_StateService.Set<uint32_t>(StateKeys::Renderer::MousePickingSelected, mappedData[0]);

        m_GraphicsService.CopyGpuImageToGpuBuffer(commandBuffer, srcAttachment, readbackBuffer);
    }

    void MousePickingPipeline::CreatePipelineLayout()
    {
        auto bindlessSetLayout = m_GraphicsService.GetBindlessDescriptorSetLayout();

        VkPushConstantRange pushConstantRange = {};
        pushConstantRange.offset = 0u;
        pushConstantRange.size = sizeof(PushConstantData);
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;

        VkPipelineLayoutCreateInfo pipelineLayoutCreateInfo = {};
        pipelineLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutCreateInfo.pNext = nullptr;
        pipelineLayoutCreateInfo.flags = 0u;
        pipelineLayoutCreateInfo.pushConstantRangeCount = 1u;
        pipelineLayoutCreateInfo.pPushConstantRanges = &pushConstantRange;
        pipelineLayoutCreateInfo.setLayoutCount = 1u;
        pipelineLayoutCreateInfo.pSetLayouts = &bindlessSetLayout;

        m_PipelineLayout =
            m_GraphicsService.CreatePipelineLayout(pipelineLayoutCreateInfo, "PipelineLayout_MousePickingPipeline");
    }

    void MousePickingPipeline::DestroyPipelineLayout()
    {
        m_GraphicsService.DestroyPipelineLayout(m_PipelineLayout);
    }

    void MousePickingPipeline::CreatePipeline()
    {
        VkFormat colorAttachmentFormat = VK_FORMAT_R32_UINT;

        VkPipelineRenderingCreateInfo renderingInfo = {};
        renderingInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
        renderingInfo.pNext = nullptr;
        renderingInfo.colorAttachmentCount = 1u;
        renderingInfo.pColorAttachmentFormats = &colorAttachmentFormat;
        renderingInfo.depthAttachmentFormat = VK_FORMAT_D32_SFLOAT;
        renderingInfo.stencilAttachmentFormat = VK_FORMAT_UNDEFINED;
        renderingInfo.viewMask = 0u;

        TextFile vertexShaderFile;
        TextFile fragmentShaderFile;

        vertexShaderFile.LoadFromDisk(m_PathService.Resolve("EngineAsset/Shader/MousePickingPipeline.vert"));
        fragmentShaderFile.LoadFromDisk(m_PathService.Resolve("EngineAsset/Shader/MousePickingPipeline.frag"));

        std::vector<uint32_t> compiledVertexShader;
        std::vector<uint32_t> compiledFragmentShader;

        m_ShaderService.CompileShader(vertexShaderFile.GetText(), compiledVertexShader,
                                      {ShaderLanguage::Glsl, ShaderStage::Vertex, BuildType::IsRelease});

        m_ShaderService.CompileShader(fragmentShaderFile.GetText(), compiledFragmentShader,
                                      {ShaderLanguage::Glsl, ShaderStage::Fragment, BuildType::IsRelease});

        auto vertexShaderModule =
            m_GraphicsService.CreateShaderModule(compiledVertexShader, "ShaderModule_MousePickingPipelineVertex");
        auto fragmentShaderModule =
            m_GraphicsService.CreateShaderModule(compiledFragmentShader, "ShaderModule_MousePickingPipelineFragment");

        std::vector<VkPipelineShaderStageCreateInfo> shaderStages;
        m_GraphicsService.CreateShaderStages(vertexShaderModule, fragmentShaderModule, shaderStages);

        std::vector<VkVertexInputBindingDescription> bindings(1u);
        bindings[0u].binding = 0u;
        bindings[0u].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        bindings[0u].stride = 32u;

        std::vector<VkVertexInputAttributeDescription> attributes(1u);
        attributes[0u].binding = 0u;
        attributes[0u].location = 0u;
        attributes[0u].offset = 0u;
        attributes[0u].format = VK_FORMAT_R32G32B32_SFLOAT;

        VkPipelineColorBlendAttachmentState colorBlendAttachment{};
        colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT;
        colorBlendAttachment.blendEnable = VK_FALSE;

        std::vector<VkDynamicState> dynamicStates = {VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT, VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT};

        GraphicsPipelineBuilder builder;
        builder.SetRenderingInfo(renderingInfo);
        builder.SetShaderStages(shaderStages);
        builder.SetVertexInputState(bindings, attributes);
        builder.SetDepthStencilState(true, true, false);
        builder.SetColorBlendAttachment(colorBlendAttachment);
        builder.SetDynamicState(dynamicStates);
        builder.SetPipelineLayout(m_PipelineLayout);

        m_Pipeline = m_GraphicsService.CreateGraphicsPipeline(builder.Build(), "GraphicsPipeline_MousePickingPipeline");

        m_GraphicsService.DestroyShaderModule(fragmentShaderModule);
        m_GraphicsService.DestroyShaderModule(vertexShaderModule);
    }

    void MousePickingPipeline::DestroyPipeline()
    {
        m_GraphicsService.DestroyGraphicsPipeline(m_Pipeline);
    }

    void MousePickingPipeline::CreateUniformBuffers(uint32_t framesInFlightCount)
    {
        m_PickingUniformBuffers = m_GraphicsService.CreateNUniformBuffer(framesInFlightCount, sizeof(PickingUniformBuffer),
                                                                         "UniformBuffer_MousePickingPipelinePicking");

        for (uint32_t i = 0; i < framesInFlightCount; i++)
        {
            m_GraphicsService.UpdateUniformBufferBindlessDescriptorSet(m_PickingUniformBuffers[i]);
        }
    }

    void MousePickingPipeline::DestroyUniformBuffers()
    {
        m_GraphicsService.QueueNBufferDeletion(m_PickingUniformBuffers);
    }

    void MousePickingPipeline::UpdatePickingUniformBuffers(uint32_t currentFrame)
    {
        auto swapchainExtent = m_GraphicsService.GetSwapchainExtent();
        auto mousePosition = m_InputService.GetMousePosition();
        auto* activeCamera = m_CameraService.GetActiveCamera();

        glm::dvec2 center(mousePosition.x,
                          static_cast<double>(swapchainExtent.height) - static_cast<double>(mousePosition.y));
        glm::dvec2 delta(1.0, 1.0);
        glm::dvec4 viewport(0.0, 0.0, swapchainExtent.width, swapchainExtent.height);

        auto pickMatrix = glm::pickMatrix(center, delta, viewport);

        PickingUniformBuffer pickingUniformBuffer{};
        pickingUniformBuffer.m_Pick =
            pickMatrix * activeCamera->GetProjectionMatrix() * activeCamera->GetRotationOnlyViewMatrix();

        auto& currentPickingUniformBuffer = m_PickingUniformBuffers[currentFrame];
        std::memcpy(currentPickingUniformBuffer.m_AllocationInfo.pMappedData, &pickingUniformBuffer,
                    sizeof(PickingUniformBuffer));
    }

    void MousePickingPipeline::CreateReadbackBuffers(uint32_t framesInFlightCount)
    {
        m_PickingReadbackBuffers.Resize(framesInFlightCount);

        for (uint32_t i = 0; i < framesInFlightCount; i++)
        {
            m_PickingReadbackBuffers[i] = m_GraphicsService.CreateGpuBuffer(
                sizeof(entt::entity), VK_BUFFER_USAGE_TRANSFER_DST_BIT,
                VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
                "Buffer_MousePickingPipelineReadbackBuffer" + std::to_string(i));
        }
    }

    void MousePickingPipeline::DestroyReadbackBuffers()
    {
        for (uint32_t i = 0; i < m_PickingReadbackBuffers.Size(); i++)
        {
            m_GraphicsService.QueueBufferDeletion(m_PickingReadbackBuffers[i]);
        }

        m_PickingReadbackBuffers.Clear();
    }

    void MousePickingPipeline::RegisterState()
    {
        m_StateService.Register<uint32_t>(StateKeys::Renderer::MousePickingSelected, entt::null);
    }
}  // namespace gce