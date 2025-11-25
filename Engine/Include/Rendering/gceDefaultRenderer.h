#pragma once

#include "Core/gceServices.h"
#include "Rendering/gceIRenderer.h"
#include "Rendering/Pipeline/gceUnlitTexturedPipeline.h"
#include "Rendering/Pipeline/gceUnlitColoredPipeline.h"
#include "Rendering/Pipeline/gceMousePickingPipeline.h"

namespace gce
{
    class DefaultRenderer : public IRenderer
    {
        public:
            DefaultRenderer(Services& services);
            ~DefaultRenderer() override = default;

            void Initialize() override;
            void Render() override;
            void Shutdown() override;

        private:
            void CheckFormatSupport();

            void CreateFramePrimitives();
            void DestroyFramePrimitives();
            void CreateFrameSynchronizationPrimitives();
            void DestroyFrameSynchronizationPrimitives();

            void CreateForwardPassColorAttachments();
            void DestroyForwardPassColorAttachments();
            void CreateForwardPassDepthAttachments();
            void DestroyForwardPassDepthAttachments();

            void RecreateSwapchain();

            void RecordCommandBuffer();
            void BeginCommandBuffer();
            void EndCommandBuffer();
            void SetViewportAndScissor();

            void BarrierBeforeForwardPass();
            void BeginForwardPass();
            void EndForwardPass();

            void BarrierBeforeSwapchainCopyPass();
            void BarrierAfterSwapchainCopyPass();

            GraphicsService& m_GraphicsService;
            LoggerService& m_LoggerService;
            GUIService& m_GUIService;
            DebugDrawService& m_DebugDrawService;

            VkDevice m_Device;
            VkSwapchainKHR m_Swapchain;
            VkQueue m_GraphicsQueue;
            VkQueue m_PresentationQueue;

            uint64_t m_MaxWaitTime;
            uint32_t m_AcquiredImage;

            const uint32_t m_FramesInFlightCount;
            uint32_t m_CurrentFrame;
            std::vector<VkCommandBuffer> m_MainCommandBuffers;
            std::vector<VkFence> m_IsFrameDoneFences;
            std::vector<VkSemaphore> m_IsImageAcquiredSemaphores;
            std::vector<VkSemaphore> m_IsRenderingDoneSemaphores;

            NGpuImage m_ForwardPassColorAttachments;
            NGpuImage m_ForwardPassDepthAttachments;

            MousePickingPipeline m_MousePickingPipeline;
            UnlitTexturedPipeline m_UnlitTexturedPipeline;
            UnlitColoredPipeline m_UnlitColoredPipeline;
    };
}  // namespace gce