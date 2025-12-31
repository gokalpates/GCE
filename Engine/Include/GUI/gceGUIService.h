#pragma once

#include "Core/gceEventService.h"
#include "Graphics/gceGraphicsService.h"

namespace gce
{
    class GUIService
    {
        public:
            GUIService(EventService& eventService, WindowService& windowService, GraphicsService& graphicsService);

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
            void AddEventListener();
            void PerformLayoutSwitch();

            EventService& m_EventService;
            WindowService& m_WindowService;
            GraphicsService& m_GraphicsService;

            VkDescriptorPool m_ImguiDescriptorPool;

            std::optional<std::string> m_PendingLayout;
    };
}  // namespace gce
