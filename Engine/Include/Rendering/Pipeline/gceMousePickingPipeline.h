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

        private:
            void CreatePipelineLayout();
            void DestroyPipelineLayout();
            void CreatePipeline();
            void DestroyPipeline();
            void CreateBuffers(uint32_t framesInFlightCount);
            void DestroyBuffers();
            void UpdatePickingUniformBuffers(uint32_t currentFrame);
            void ReadPickingResultStorageBuffers(uint32_t currentFrame);

            GraphicsService& m_GraphicsService;
            ShaderService& m_ShaderService;
            LoggerService& m_LoggerService;
            PathService& m_PathService;
            CameraService& m_CameraService;
            SceneService& m_SceneService;
            ResourceManagerService& m_ResourceManagerService;

            VkPipelineLayout m_PipelineLayout;
            VkPipeline m_Pipeline;

            NGpuBuffer m_PickingUniformBuffers;
            NGpuBuffer m_PickingResultStorageBuffers;
    };
}  // namespace gce