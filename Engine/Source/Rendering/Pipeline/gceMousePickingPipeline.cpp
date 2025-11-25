#include "Rendering/Pipeline/gceMousePickingPipeline.h"

#include "Core/gceException.h"

namespace gce
{
    MousePickingPipeline::MousePickingPipeline(Services& services)
        : m_GraphicsService(services.GetGraphicsService()),
          m_ShaderService(services.GetShaderService()),
          m_LoggerService(services.GetLoggerService())
    {
    }

    void MousePickingPipeline::Initialize()
    {
    }

    void MousePickingPipeline::Shutdown()
    {
    }

    void MousePickingPipeline::Draw(const VkCommandBuffer& commandBuffer, uint32_t currentFrame)
    {
    }
}  // namespace gce