#pragma once

#include <vector>

#include <volk.h>

namespace gce
{
    class GraphicsPipelineBuilder
    {
        public:
            GraphicsPipelineBuilder();

            const VkGraphicsPipelineCreateInfo& Build();

            GraphicsPipelineBuilder& SetRenderingInfo(const VkPipelineRenderingCreateInfo& renderingInfo);
            GraphicsPipelineBuilder& SetVertexInputState(const std::vector<VkVertexInputBindingDescription>& bindings,
                                                         const std::vector<VkVertexInputAttributeDescription>& attributes);
            GraphicsPipelineBuilder& SetPrimitiveTopology(const VkPrimitiveTopology& topology);
            GraphicsPipelineBuilder& SetShaderStages(const std::vector<VkPipelineShaderStageCreateInfo>& stages);
            GraphicsPipelineBuilder& SetViewportState(const VkViewport& viewport, const VkRect2D& scissor);
            GraphicsPipelineBuilder& SetViewportStates(const std::vector<VkViewport>& viewports,
                                                       const std::vector<VkRect2D>& scissors);
            GraphicsPipelineBuilder& SetPolygonMode(const VkPolygonMode& polygonMode);
            GraphicsPipelineBuilder& SetCullMode(const VkCullModeFlags& cullMode);
            GraphicsPipelineBuilder& SetFrontFace(const VkFrontFace& frontFace);
            GraphicsPipelineBuilder& SetDepthStencilState(bool depthTestEnabled,
                                                          bool depthWriteEnabled,
                                                          bool stencilTestEnabled);
            GraphicsPipelineBuilder& SetDepthCompareOperation(const VkCompareOp& depthCompareOperation);
            GraphicsPipelineBuilder& SetColorBlendAttachment(const VkPipelineColorBlendAttachmentState& attachment);
            GraphicsPipelineBuilder& SetColorBlendAttachments(
                const std::vector<VkPipelineColorBlendAttachmentState>& attachments);
            GraphicsPipelineBuilder& SetDynamicState(const std::vector<VkDynamicState>& dynamicStates);
            GraphicsPipelineBuilder& SetPipelineLayout(VkPipelineLayout pipelineLayout);

        private:
            void Reset();

            VkGraphicsPipelineCreateInfo m_GraphicsPipelineCreateInfo;
            VkPipelineVertexInputStateCreateInfo m_VertexInputState;
            VkPipelineInputAssemblyStateCreateInfo m_InputAssemblyState;
            VkPipelineTessellationStateCreateInfo m_TesselationState;
            VkPipelineViewportStateCreateInfo m_ViewportState;
            VkPipelineRasterizationStateCreateInfo m_RasterizationState;
            VkPipelineMultisampleStateCreateInfo m_MultisampleState;
            VkPipelineDepthStencilStateCreateInfo m_DepthStencilState;
            VkPipelineColorBlendStateCreateInfo m_ColorBlendState;
            VkPipelineDynamicStateCreateInfo m_DynamicState;
    };
}  // namespace gce
