#pragma once

#include "Core/gceServices.h"

namespace gce
{
    class MousePickingPipeline
    {
        public:
            MousePickingPipeline(Services& services);

            void Initialize(uint32_t framesInFlightCount);
            void Shutdown();

            void Draw(const VkCommandBuffer& commandBuffer, uint32_t currentFrame);
            void Readback(const VkCommandBuffer& commandBuffer, const GpuImage& srcAttachment, uint32_t currentFrame);

        private:
            void CreatePipelineLayout();
            void DestroyPipelineLayout();
            void CreatePipeline();
            void DestroyPipeline();
            void CreateUniformBuffers(uint32_t framesInFlightCount);
            void DestroyUniformBuffers();
            void UpdatePickingUniformBuffers(uint32_t currentFrame);
            void CreateReadbackBuffers(uint32_t framesInFlightCount);
            void DestroyReadbackBuffers();
            void InitializeState();

            GraphicsService& m_GraphicsService;
            ShaderService& m_ShaderService;
            PathService& m_PathService;
            CameraService& m_CameraService;
            SceneService& m_SceneService;
            ResourceManagerService& m_ResourceManagerService;
            InputService& m_InputService;
            StateService& m_StateService;

            VkPipelineLayout m_PipelineLayout;
            VkPipeline m_Pipeline;

            NGpuBuffer m_PickingUniformBuffers;
            NGpuBuffer m_PickingReadbackBuffers;
    };
}  // namespace gce