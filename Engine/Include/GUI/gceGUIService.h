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

            void ScheduleLayoutSwitch(const std::string& layout);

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
            void PerformLayoutSwitch();
            void ResetLayoutToDefault();

            WindowService& m_WindowService;
            GraphicsService& m_GraphicsService;

            VkDescriptorPool m_ImguiDescriptorPool;

            std::optional<std::string> m_PendingLayout;
    };
}  // namespace gce
