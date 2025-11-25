#include "Rendering/Pipeline/gceMousePickingPipeline.h"

#include "Core/gceException.h"

namespace gce
{
    MousePickingPipeline::MousePickingPipeline(Services& services, uint32_t framesInFlightCount)
        : m_GraphicsService(services.GetGraphicsService()),
          m_ShaderService(services.GetShaderService()),
          m_LoggerService(services.GetLoggerService()),
          m_FramesInFlightCount(framesInFlightCount)
    {
    }

    void MousePickingPipeline::Initialize()
    {
        CheckFormatSupport();

        m_MousePickingPassIDAttachments = m_GraphicsService.CreateNGpuImage(
            m_FramesInFlightCount, 1u, 1u, VK_FORMAT_R32_UINT, 1u,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT, VK_IMAGE_ASPECT_COLOR_BIT,
            "Image_MousePickingPassIDAttachment", "ImageView_MousePickingPassIDAttachment");

        m_MousePickingPassDepthAttachments = m_GraphicsService.CreateNGpuImage(
            m_FramesInFlightCount, 1u, 1u, VK_FORMAT_D32_SFLOAT, 1U, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
            VK_IMAGE_ASPECT_DEPTH_BIT, "Image_MousePickingPassDepthAttachment", "ImageView_MousePickingPassDepthAttachment");
    }

    void MousePickingPipeline::Draw(const VkCommandBuffer& commandBuffer, uint32_t currentFrame)
    {
    }

    void MousePickingPipeline::Shutdown()
    {
        m_GraphicsService.QueueNImageDeletion(m_MousePickingPassDepthAttachments);
        m_GraphicsService.QueueNImageDeletion(m_MousePickingPassIDAttachments);
    }

    void MousePickingPipeline::CheckFormatSupport()
    {
        if (!m_GraphicsService.IsFormatSupported(VK_FORMAT_R32_UINT, VK_IMAGE_TILING_OPTIMAL,
                                                 VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT))
        {
            m_LoggerService.Error("Selected GPU does not support required mouse picking pass id attachment format.");
            GCE_THROW_EXCEPTION;
        }

        if (!m_GraphicsService.IsFormatSupported(VK_FORMAT_D32_SFLOAT, VK_IMAGE_TILING_OPTIMAL,
                                                 VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT))
        {
            m_LoggerService.Error("Selected GPU does not support required mouse picking pass depth attachment format.");
            GCE_THROW_EXCEPTION;
        }
    }
}  // namespace gce