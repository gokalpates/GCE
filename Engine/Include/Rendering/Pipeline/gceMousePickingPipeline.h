#pragma once

#include "Core/gceServices.h"

namespace gce
{
    class MousePickingPipeline
    {
        public:
            MousePickingPipeline(Services& services);

            void Initialize();
            void Shutdown();
            
            void Draw(const VkCommandBuffer& commandBuffer, uint32_t currentFrame);

        private:
            GraphicsService& m_GraphicsService;
            ShaderService& m_ShaderService;
            LoggerService& m_LoggerService;
    };
}  // namespace gce