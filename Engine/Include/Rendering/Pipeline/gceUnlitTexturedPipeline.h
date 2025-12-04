#pragma once

#include "Core/gceServices.h"

namespace gce
{
    class UnlitTexturedPipeline
    {
        public:
            UnlitTexturedPipeline(Services& services);

            void Initialize(uint32_t framesInFlightCount);
            void Shutdown();

            void Draw(const VkCommandBuffer& commandBuffer, uint32_t currentFrame);

        private:
            void CreatePipelineLayout();
            void DestroyPipelineLayout();
            void CreatePipeline();
            void DestroyPipeline();
            void CreateCameraUniformBuffers(uint32_t framesInFlightCount);
            void DestroyCameraUniformBuffers();
            void UpdateCameraUniformBuffers(uint32_t currentFrame);

            GraphicsService& m_GraphicsService;
            ShaderService& m_ShaderService;
            ResourceManagerService& m_ResourceManagerService;
            CameraService& m_CameraService;
            SceneService& m_SceneService;
            PathService& m_PathService;

            VkPipelineLayout m_PipelineLayout;
            VkPipeline m_Pipeline;

            NGpuBuffer m_CameraUniformBuffers;
    };
}  // namespace gce