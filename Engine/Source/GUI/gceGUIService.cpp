#include "GUI/gceGUIService.h"

#include <array>

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_vulkan.h>

#include "Core/gceException.h"

namespace gce
{
    GUIService::GUIService(LoggerService& loggerService,
                           EventService& eventService,
                           WindowService& windowService,
                           GraphicsService& graphicsService)
        : m_LoggerService(loggerService),
          m_EventService(eventService),
          m_WindowService(windowService),
          m_GraphicsService(graphicsService),
          m_ImguiDescriptorPool(VK_NULL_HANDLE)
    {
    }

    void GUIService::Initialize()
    {
        VkFormat renderingFormat = VK_FORMAT_R8G8B8A8_UNORM;

        if (!m_GraphicsService.IsFormatSupported(renderingFormat, VK_IMAGE_TILING_OPTIMAL,
                                                 VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT))
        {
            m_LoggerService.Error("Selected GPU does not support required color attachment format.");
            GCE_THROW_EXCEPTION;
        }

        CreateImguiDescriptorPool();

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();

        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        io.ConfigWindowsMoveFromTitleBarOnly = true;

        ImGui_ImplSDL3_InitForVulkan(m_WindowService.GetWindow());

        ImGui_ImplVulkan_InitInfo imguiInitInfo = {};
        imguiInitInfo.Instance = m_GraphicsService.GetInstance();
        imguiInitInfo.PhysicalDevice = m_GraphicsService.GetPhysicalDevice();
        imguiInitInfo.Device = m_GraphicsService.GetLogicalDevice();
        imguiInitInfo.QueueFamily = m_GraphicsService.GetGraphicsQueueIndex();
        imguiInitInfo.Queue = m_GraphicsService.GetGraphicsQueue();
        imguiInitInfo.PipelineCache = nullptr;
        imguiInitInfo.DescriptorPool = m_ImguiDescriptorPool;
        imguiInitInfo.PipelineInfoMain.RenderPass = nullptr;
        imguiInitInfo.PipelineInfoMain.Subpass = 0u;
        imguiInitInfo.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
        imguiInitInfo.MinImageCount = 2u;
        imguiInitInfo.ImageCount = m_GraphicsService.GetSwapchainImageCount();
        imguiInitInfo.Allocator = nullptr;
        imguiInitInfo.CheckVkResultFn = nullptr;
        imguiInitInfo.UseDynamicRendering = true;
        imguiInitInfo.PipelineInfoMain.PipelineRenderingCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
        imguiInitInfo.PipelineInfoMain.PipelineRenderingCreateInfo.colorAttachmentCount = 1u;
        imguiInitInfo.PipelineInfoMain.PipelineRenderingCreateInfo.pColorAttachmentFormats = &renderingFormat;
        imguiInitInfo.PipelineInfoMain.PipelineRenderingCreateInfo.depthAttachmentFormat = VK_FORMAT_UNDEFINED;
        imguiInitInfo.PipelineInfoMain.PipelineRenderingCreateInfo.stencilAttachmentFormat = VK_FORMAT_UNDEFINED;
        imguiInitInfo.PipelineInfoMain.PipelineRenderingCreateInfo.viewMask = 0u;
        imguiInitInfo.PipelineInfoMain.PipelineRenderingCreateInfo.pNext = nullptr;

        ImGui_ImplVulkan_Init(&imguiInitInfo);

        m_EventService.AddEventListener([this](const SDL_Event* event) { ImGui_ImplSDL3_ProcessEvent(event); });
    }

    void GUIService::ScheduleLayoutSwitch(const std::string& layout)
    {
        m_PendingLayout = layout;
    }

    void GUIService::BeginFrame()
    {
        PerformLayoutSwitch();

        ImGui_ImplSDL3_NewFrame();
        ImGui_ImplVulkan_NewFrame();
        ImGui::NewFrame();
    }

    void GUIService::EndFrame()
    {
        ImGui::Render();

        // Imgui's Vulkan backend is misusing swapchain, So multi-viewport is disabled until fix is applied.
        auto& io = ImGui::GetIO();
        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
        {
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
        }
    }

    void GUIService::Shutdown()
    {
        ImGui_ImplVulkan_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
        DestroyImguiDescriptorPool();
    }

    void GUIService::BeginGUIPass(const VkCommandBuffer& commandBuffer,
                                  const gce::GpuImage& colorAttachment,
                                  const VkRect2D& renderArea)
    {
        VkClearValue colorAttachmentClearValue = {};
        colorAttachmentClearValue.color = {0.f, 0.f, 0.f, 0.f};

        VkRenderingAttachmentInfo colorAttachmentInfo = {};
        colorAttachmentInfo.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
        colorAttachmentInfo.pNext = nullptr;
        colorAttachmentInfo.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        colorAttachmentInfo.imageView = colorAttachment.m_FullImageView;
        colorAttachmentInfo.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        colorAttachmentInfo.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachmentInfo.clearValue = colorAttachmentClearValue;

        VkRenderingInfo renderingInfo = {};
        renderingInfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
        renderingInfo.pNext = nullptr;
        renderingInfo.flags = 0u;
        renderingInfo.layerCount = 1u;
        renderingInfo.renderArea = renderArea;
        renderingInfo.colorAttachmentCount = 1u;
        renderingInfo.pColorAttachments = &colorAttachmentInfo;
        renderingInfo.pDepthAttachment = nullptr;
        renderingInfo.pStencilAttachment = nullptr;
        renderingInfo.viewMask = 0u;

        vkCmdBeginRendering(commandBuffer, &renderingInfo);
    }

    void GUIService::EndGUIPass(const VkCommandBuffer& commandBuffer)
    {
        vkCmdEndRendering(commandBuffer);
    }

    void GUIService::Draw(const VkCommandBuffer& commandBuffer)
    {
        m_GraphicsService.BeginCommandLabel(commandBuffer, "GUI Pipeline", glm::vec4(1.f, 1.f, 1.f, 1.f));

        ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), commandBuffer);

        m_GraphicsService.EndCommandLabel(commandBuffer);
    }

    void GUIService::CreateImguiDescriptorPool()
    {
        constexpr uint32_t imguiDescriptorCounts = 1000u;
        constexpr uint32_t maxSetsCount = 1000u;

        std::array<VkDescriptorPoolSize, 11u> poolSizes = {{{VK_DESCRIPTOR_TYPE_SAMPLER, imguiDescriptorCounts},
                                                            {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, imguiDescriptorCounts},
                                                            {VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, imguiDescriptorCounts},
                                                            {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, imguiDescriptorCounts},
                                                            {VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, imguiDescriptorCounts},
                                                            {VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, imguiDescriptorCounts},
                                                            {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, imguiDescriptorCounts},
                                                            {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, imguiDescriptorCounts},
                                                            {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, imguiDescriptorCounts},
                                                            {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC, imguiDescriptorCounts},
                                                            {VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, imguiDescriptorCounts}}};

        VkDescriptorPoolCreateInfo descriptorPoolCreateInfo = {};
        descriptorPoolCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        descriptorPoolCreateInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
        descriptorPoolCreateInfo.maxSets = maxSetsCount;
        descriptorPoolCreateInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
        descriptorPoolCreateInfo.pPoolSizes = poolSizes.data();

        m_ImguiDescriptorPool = m_GraphicsService.CreateDescriptorPool(descriptorPoolCreateInfo, "Service_ImguiDescriptorPool");
    }

    void GUIService::DestroyImguiDescriptorPool()
    {
        m_GraphicsService.DestroyDescriptorPool(m_ImguiDescriptorPool);
    }

    void GUIService::PerformLayoutSwitch()
    {
        if (!m_PendingLayout)
        {
            return;
        }

        ImGui::LoadIniSettingsFromMemory(m_PendingLayout->c_str(), m_PendingLayout->size());
        m_PendingLayout.reset();
    }

}  // namespace gce
