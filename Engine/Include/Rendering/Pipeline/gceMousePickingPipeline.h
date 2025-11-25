#pragma once

#include "Core/gceServices.h"

namespace gce
{
    class MousePickingPipeline
    {
        public:
            MousePickingPipeline(Services& services);

            void Initialize(uint32_t framesInFlightCount);
            void Draw(const VkCommandBuffer& commandBuffer, uint32_t currentFrame);
            void Shutdown();

        private:
    };
}  // namespace gce