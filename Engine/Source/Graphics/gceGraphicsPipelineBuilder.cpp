#include "Graphics/gceGraphicsPipelineBuilder.h"

namespace gce
{
    gce::GraphicsPipelineBuilder::GraphicsPipelineBuilder()
        : m_GraphicsPipelineCreateInfo({}),
          m_VertexInputState({}),
          m_InputAssemblyState({}),
          m_TesselationState({}),
          m_ViewportState({}),
          m_RasterizationState({}),
          m_MultisampleState({}),
          m_DepthStencilState({}),
          m_ColorBlendState({}),
          m_DynamicState({})
    {
        Reset();
    }

    const VkGraphicsPipelineCreateInfo& GraphicsPipelineBuilder::Build()
    {
        return m_GraphicsPipelineCreateInfo;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetRenderingInfo(const VkPipelineRenderingCreateInfo& renderingInfo)
    {
        m_GraphicsPipelineCreateInfo.pNext = &renderingInfo;

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetVertexInputState(
        const std::vector<VkVertexInputBindingDescription>& bindings,
        const std::vector<VkVertexInputAttributeDescription>& attributes)
    {
        m_VertexInputState.vertexBindingDescriptionCount = static_cast<uint32_t>(bindings.size());
        m_VertexInputState.vertexAttributeDescriptionCount = static_cast<uint32_t>(attributes.size());
        m_VertexInputState.pVertexBindingDescriptions = bindings.data();
        m_VertexInputState.pVertexAttributeDescriptions = attributes.data();

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetPrimitiveTopology(const VkPrimitiveTopology& topology)
    {
        m_InputAssemblyState.topology = topology;

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetShaderStages(
        const std::vector<VkPipelineShaderStageCreateInfo>& stages)
    {
        m_GraphicsPipelineCreateInfo.stageCount = static_cast<uint32_t>(stages.size());
        m_GraphicsPipelineCreateInfo.pStages = stages.data();

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetViewportState(const VkViewport& viewport, const VkRect2D& scissor)
    {
        m_ViewportState.viewportCount = 1u;
        m_ViewportState.pViewports = &viewport;
        m_ViewportState.scissorCount = 1u;
        m_ViewportState.pScissors = &scissor;

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetViewportStates(const std::vector<VkViewport>& viewports,
                                                                        const std::vector<VkRect2D>& scissors)
    {
        m_ViewportState.viewportCount = static_cast<uint32_t>(viewports.size());
        m_ViewportState.pViewports = viewports.data();
        m_ViewportState.scissorCount = static_cast<uint32_t>(scissors.size());
        m_ViewportState.pScissors = scissors.data();

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetPolygonMode(const VkPolygonMode& polygonMode)
    {
        m_RasterizationState.polygonMode = polygonMode;

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetCullMode(const VkCullModeFlags& cullMode)
    {
        m_RasterizationState.cullMode = cullMode;

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetFrontFace(const VkFrontFace& frontFace)
    {
        m_RasterizationState.frontFace = frontFace;

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetDepthStencilState(bool depthTestEnabled,
                                                                           bool depthWriteEnabled,
                                                                           bool stencilTestEnabled)
    {
        m_DepthStencilState.depthTestEnable = depthTestEnabled;
        m_DepthStencilState.depthWriteEnable = depthWriteEnabled;
        m_DepthStencilState.stencilTestEnable = stencilTestEnabled;

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetDepthCompareOperation(const VkCompareOp& depthCompareOperation)
    {
        m_DepthStencilState.depthCompareOp = depthCompareOperation;

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetColorBlendAttachment(
        const VkPipelineColorBlendAttachmentState& attachment)
    {
        m_ColorBlendState.attachmentCount = 1u;
        m_ColorBlendState.pAttachments = &attachment;

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetColorBlendAttachments(
        const std::vector<VkPipelineColorBlendAttachmentState>& attachments)
    {
        m_ColorBlendState.attachmentCount = static_cast<uint32_t>(attachments.size());
        m_ColorBlendState.pAttachments = attachments.data();

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetDynamicState(const std::vector<VkDynamicState>& dynamicStates)
    {
        m_DynamicState.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size());
        m_DynamicState.pDynamicStates = dynamicStates.data();

        return *this;
    }

    GraphicsPipelineBuilder& GraphicsPipelineBuilder::SetPipelineLayout(VkPipelineLayout pipelineLayout)
    {
        m_GraphicsPipelineCreateInfo.layout = pipelineLayout;

        return *this;
    }

    void GraphicsPipelineBuilder::Reset()
    {
        // Graphics pipeline.
        m_GraphicsPipelineCreateInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        m_GraphicsPipelineCreateInfo.pNext = nullptr;
        m_GraphicsPipelineCreateInfo.flags = 0u;
        m_GraphicsPipelineCreateInfo.pVertexInputState = &m_VertexInputState;
        m_GraphicsPipelineCreateInfo.pInputAssemblyState = &m_InputAssemblyState;
        m_GraphicsPipelineCreateInfo.pTessellationState = &m_TesselationState;
        m_GraphicsPipelineCreateInfo.pViewportState = &m_ViewportState;
        m_GraphicsPipelineCreateInfo.pRasterizationState = &m_RasterizationState;
        m_GraphicsPipelineCreateInfo.pMultisampleState = &m_MultisampleState;
        m_GraphicsPipelineCreateInfo.pDepthStencilState = &m_DepthStencilState;
        m_GraphicsPipelineCreateInfo.pColorBlendState = &m_ColorBlendState;
        m_GraphicsPipelineCreateInfo.pDynamicState = &m_DynamicState;
        m_GraphicsPipelineCreateInfo.renderPass = nullptr;
        m_GraphicsPipelineCreateInfo.subpass = 0u;
        m_GraphicsPipelineCreateInfo.basePipelineHandle = nullptr;
        m_GraphicsPipelineCreateInfo.basePipelineIndex = 0u;

        // Shader stages.
        m_GraphicsPipelineCreateInfo.stageCount = 0u;
        m_GraphicsPipelineCreateInfo.pStages = nullptr;

        // Vertex input state.
        m_VertexInputState.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        m_VertexInputState.pNext = nullptr;
        m_VertexInputState.flags = 0u;
        m_VertexInputState.vertexBindingDescriptionCount = 0u;
        m_VertexInputState.pVertexBindingDescriptions = nullptr;
        m_VertexInputState.vertexAttributeDescriptionCount = 0u;
        m_VertexInputState.pVertexAttributeDescriptions = nullptr;

        // Input assembly state.
        m_InputAssemblyState.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        m_InputAssemblyState.pNext = nullptr;
        m_InputAssemblyState.flags = 0u;
        m_InputAssemblyState.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        m_InputAssemblyState.primitiveRestartEnable = false;

        // Tesselation state.
        m_TesselationState.sType = VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_STATE_CREATE_INFO;
        m_TesselationState.pNext = nullptr;
        m_TesselationState.flags = 0u;
        m_TesselationState.patchControlPoints = 4u;

        // Viewport state.
        m_ViewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        m_ViewportState.pNext = nullptr;
        m_ViewportState.flags = 0u;
        m_ViewportState.viewportCount = 0u;
        m_ViewportState.pViewports = nullptr;
        m_ViewportState.scissorCount = 0u;
        m_ViewportState.pScissors = nullptr;

        // Rasterization state.
        m_RasterizationState.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        m_RasterizationState.pNext = nullptr;
        m_RasterizationState.flags = 0u;
        m_RasterizationState.depthClampEnable = VK_FALSE;
        m_RasterizationState.rasterizerDiscardEnable = VK_FALSE;
        m_RasterizationState.polygonMode = VK_POLYGON_MODE_FILL;
        m_RasterizationState.cullMode = VK_CULL_MODE_BACK_BIT;
        m_RasterizationState.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
        m_RasterizationState.depthBiasEnable = VK_FALSE;
        m_RasterizationState.depthBiasConstantFactor = 0.f;
        m_RasterizationState.depthBiasClamp = 0.f;
        m_RasterizationState.depthBiasSlopeFactor = 0.f;
        m_RasterizationState.lineWidth = 1.f;

        // Multisample state.
        m_MultisampleState.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        m_MultisampleState.pNext = nullptr;
        m_MultisampleState.flags = 0u;
        m_MultisampleState.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        m_MultisampleState.sampleShadingEnable = VK_FALSE;
        m_MultisampleState.minSampleShading = 0.f;
        m_MultisampleState.pSampleMask = nullptr;
        m_MultisampleState.alphaToCoverageEnable = VK_FALSE;
        m_MultisampleState.alphaToOneEnable = VK_FALSE;

        // Depth stencil state.
        m_DepthStencilState.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        m_DepthStencilState.pNext = nullptr;
        m_DepthStencilState.flags = 0u;
        m_DepthStencilState.depthTestEnable = VK_TRUE;
        m_DepthStencilState.depthWriteEnable = VK_TRUE;
        m_DepthStencilState.depthCompareOp = VK_COMPARE_OP_GREATER;
        m_DepthStencilState.depthBoundsTestEnable = VK_FALSE;
        m_DepthStencilState.minDepthBounds = 0.f;
        m_DepthStencilState.maxDepthBounds = 1.f;
        m_DepthStencilState.stencilTestEnable = VK_FALSE;
        m_DepthStencilState.front = {};
        m_DepthStencilState.back = {};

        // Color blend state.
        m_ColorBlendState.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        m_ColorBlendState.pNext = nullptr;
        m_ColorBlendState.flags = 0u;
        m_ColorBlendState.logicOpEnable = VK_FALSE;
        m_ColorBlendState.logicOp = VK_LOGIC_OP_NO_OP;
        m_ColorBlendState.attachmentCount = 0u;
        m_ColorBlendState.pAttachments = nullptr;

        // Dynamic state.
        m_DynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        m_DynamicState.pNext = nullptr;
        m_DynamicState.flags = 0u;
        m_DynamicState.dynamicStateCount = 0u;
        m_DynamicState.pDynamicStates = nullptr;
    }
}  // namespace gce