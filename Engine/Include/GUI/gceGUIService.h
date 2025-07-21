#pragma once

#include "Graphics/gceGraphicsService.h"

namespace gce
{
    class GUIService
    {
        public:
            GUIService(WindowService& windowService, GraphicsService& graphicsService);

            void Initialize();
            void Shutdown();

            void BeginFrame();
            void EndFrame();

            void BeginGUIPass(const VkCommandBuffer& commandBuffer,
                              const gce::GpuImage& colorAttachment,
                              const VkRect2D& renderArea);
            void EndGUIPass(const VkCommandBuffer& commandBuffer);

            void Draw(const VkCommandBuffer& commandBuffer);

        private:
            void CreateImguiDescriptorPool();
            void DestroyImguiDescriptorPool();

            WindowService& m_WindowService;
            GraphicsService& m_GraphicsService;

            VkDescriptorPool m_ImguiDescriptorPool;
    };
}  // namespace gce
