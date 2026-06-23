#pragma once

#include <volk.h>
#include <glm/glm.hpp>
#include <vk_mem_alloc.h>

#include "Core/gceLoggerService.h"
#include "Core/gceEventService.h"
#include "Core/gceWindowService.h"
#include "Core/gceCpuBufferView.h"
#include "Core/gceCpuImage.h"
#include "Graphics/gceGpuImage.h"
#include "Graphics/gceGpuBuffer.h"
#include "Graphics/gceDescriptorIndexManager.h"
#include "Graphics/gceNGpuBuffer.h"
#include "Graphics/gceNGpuImage.h"
#include "Graphics/gceGpuDeletionQueue.h"

namespace gce
{
    class GraphicsService
    {
        public:
            GraphicsService(LoggerService& loggerService, EventService& eventService, WindowService& windowService);

            void Initialize();
            void Shutdown();

            // Instance related functions.
            VkInstance GetInstance() const;

            // Physical device related functions.
            VkPhysicalDevice GetPhysicalDevice() const;

            // Logical Device (Device) related functions.
            VkDevice GetLogicalDevice() const;
            const VkPhysicalDeviceFeatures& GetLogicalDeviceFeatures() const;
            const VkPhysicalDeviceProperties& GetLogicalDeviceProperties() const;

            // Format related functions.
            VkFormat FindSupportedFormatInCandidates(const std::vector<VkFormat>& candidates,
                                                     VkImageTiling imageTiling,
                                                     VkFormatFeatureFlags features) const;
            bool IsFormatSupported(VkFormat format, VkImageTiling imageTiling, VkFormatFeatureFlags features) const;
            bool CheckFormatHasDepth(VkFormat format) const;
            bool CheckFormatHasStencil(VkFormat format) const;

            // Queue related functions.
            uint32_t GetGraphicsQueueIndex() const;
            VkQueue GetGraphicsQueue() const;
            uint32_t GetPresentationQueueIndex() const;
            VkQueue GetPresentationQueue() const;

            // Swapchain related functions.
            VkSwapchainKHR GetSwapchain() const;
            const GpuImage& GetSwapchainGpuImage(uint32_t imageIndex) const;
            VkExtent2D GetSwapchainExtent() const;
            VkFormat GetSwapchainFormat() const;
            uint32_t GetSwapchainImageCount() const;
            VkSwapchainKHR RecreateSwapchain(const std::function<void()>& onResourcesDestroy,
                                             const std::function<void()>& onResourcesCreate);

            // Descriptor pool related functions.
            VkDescriptorPool CreateDescriptorPool(const VkDescriptorPoolCreateInfo& descriptorPoolCreateInfo,
                                                  const std::string& debugName) const;
            void DestroyDescriptorPool(VkDescriptorPool& descriptorPool) const;

            // Bindless descriptor set related functions.
            VkDescriptorSetLayout GetBindlessDescriptorSetLayout() const;
            VkDescriptorSet GetBindlessDescriptorSet() const;
            void UpdateStorageBufferBindlessDescriptorSet(GpuBuffer& gpuBuffer);
            void UpdateUniformBufferBindlessDescriptorSet(GpuBuffer& gpuBuffer);
            void UpdateImageBindlessDescriptorSet(GpuImage& gpuImage, const VkSampler& sampler);
            void UpdateImageBindlessDescriptorSet(GpuImage& gpuImage);

            // Command buffer management.
            VkCommandBuffer AllocateCommandBuffer(const std::string& debugName = "CommandBuffer_Unnamed") const;
            void FreeCommandBuffer(VkCommandBuffer& commandBuffer) const;
            VkCommandBuffer BeginOneTimeCommandBuffer() const;
            void EndOneTimeCommandBuffer(VkCommandBuffer& commandBuffer) const;

            // Shader management.
            VkShaderModule CreateShaderModule(const std::vector<uint32_t>& binary,
                                              const std::string& debugName = "ShaderModule_Unnamed") const;
            void DestroyShaderModule(VkShaderModule& shaderModule) const;
            VkPipelineShaderStageCreateInfo CreateShaderStage(const VkShaderModule& shaderModule,
                                                              VkShaderStageFlagBits shaderStage) const;
            void CreateShaderStages(const VkShaderModule& vertexShaderModule,
                                    const VkShaderModule& fragmentShaderModule,
                                    std::vector<VkPipelineShaderStageCreateInfo>& shaderStages) const;
            void CreateShaderStages(const VkShaderModule& vertexShaderModule,
                                    const VkShaderModule& geometryShaderModule,
                                    const VkShaderModule& fragmentShaderModule,
                                    std::vector<VkPipelineShaderStageCreateInfo>& shaderStages) const;

            // Pipeline layout management.
            VkPipelineLayout CreatePipelineLayout(const VkPipelineLayoutCreateInfo& pipelineLayoutCreateInfo,
                                                  const std::string& debugName = "PipelineLayout_Unnamed") const;
            void DestroyPipelineLayout(VkPipelineLayout& pipelineLayout) const;

            // Graphics pipeline management.
            VkPipeline CreateGraphicsPipeline(const VkGraphicsPipelineCreateInfo& graphicsPipelineCreateInfo,
                                              const std::string& debugName = "GraphicsPipeline_Unnamed") const;
            void DestroyGraphicsPipeline(VkPipeline& pipeline) const;

            // Sampler management.
            VkSampler GetNearestClampSampler() const;
            VkSampler GetNearestRepeatSampler() const;
            VkSampler GetLinearClampSampler() const;
            VkSampler GetLinearRepeatSampler() const;
            VkSampler CreateSampler(VkSamplerAddressMode addressMode,
                                    VkFilter minFilter,
                                    VkFilter magFilter,
                                    float minLod,
                                    float maxLod,
                                    const std::string& debugName = "Sampler_Unnamed") const;
            void DestroySampler(VkSampler& sampler) const;

            // Deletion queue related methods.
            void ExecuteQueuedDeletionOperations();
            void SetDeletionDelayAmountInFrames(uint32_t delayAmountInFrames);
            void QueueBufferDeletion(GpuBuffer& gpuBuffer);
            void QueueNBufferDeletion(NGpuBuffer& nGpuBuffer);
            void QueueImageDeletion(GpuImage& gpuImage);
            void QueueNImageDeletion(NGpuImage& nGpuImage);

            // Gpu image management.
            GpuImage CreateGpuImage(uint32_t width,
                                    uint32_t height,
                                    VkFormat format,
                                    uint32_t mipLevels,
                                    VkImageUsageFlags usage,
                                    VkImageAspectFlags imageAspect,
                                    const std::string& imageDebugName = "Image_Unnamed",
                                    const std::string& imageViewDebugName = "ImageView_Unnamed") const;
            NGpuImage CreateNGpuImage(uint32_t count,
                                      uint32_t width,
                                      uint32_t height,
                                      VkFormat format,
                                      uint32_t mipLevels,
                                      VkImageUsageFlags usage,
                                      VkImageAspectFlags imageAspect,
                                      const std::string& imageDebugName = "Image_Unnamed",
                                      const std::string& imageViewDebugName = "ImageView_Unnamed") const;
            GpuImage CreateSampledGpuImage(const CpuImage& cpuImage,
                                           bool generateMipmaps,
                                           const std::string& imageDebugName = "Image_Unnamed",
                                           const std::string& imageViewDebugName = "ImageView_Unnamed",
                                           const std::string& stagingBufferDebugName = "StagingBuffer_Unnamed") const;

            void BlitGpuImageToGpuImage(const VkCommandBuffer& commandBuffer,
                                        const GpuImage& srcGpuImage,
                                        const GpuImage& dstGpuImage) const;

            void CopyGpuImageToGpuImage(const VkCommandBuffer& commandBuffer,
                                        const GpuImage& srcGpuImage,
                                        const GpuImage& dstGpuImage) const;

            void CopyGpuImageToGpuBuffer(const VkCommandBuffer& commandBuffer,
                                         const GpuImage& srcGpuImage,
                                         const GpuBuffer& dstGpuBuffer) const;

            // Image view management.
            VkImageView CreateImageView(const VkImage& image,
                                        VkFormat format,
                                        uint32_t mipLevels,
                                        VkImageAspectFlags imageAspect,
                                        const std::string& debugName = "ImageView_Unnamed") const;
            void DestroyImageView(VkImageView& imageView) const;

            // Gpu buffer management.
            GpuBuffer CreateGpuBuffer(uint64_t size,
                                      VkBufferUsageFlags bufferUsage,
                                      VmaAllocationCreateFlags allocationCreateFlags,
                                      const std::string& debugName = "Buffer_Unnamed") const;
            GpuBuffer CreateStagingBuffer(const CpuBufferView& buffer,
                                          const std::string& debugName = "StagingBuffer_Unnamed") const;
            GpuBuffer CreateVertexBuffer(const CpuBufferView& buffer,
                                         const std::string& vertexBufferDebugName = "VertexBuffer_Unnamed",
                                         const std::string& stagingBufferDebugName = "StagingBuffer_Unnamed") const;
            GpuBuffer CreateIndexBuffer(const CpuBufferView& buffer,
                                        const std::string& indexBufferDebugName = "IndexBuffer_Unnamed",
                                        const std::string& stagingBufferDebugName = "StagingBuffer_Unnamed") const;
            GpuBuffer CreateUniformBuffer(uint64_t size,
                                          const std::string& uniformBufferDebugName = "UniformBuffer_Unnamed") const;
            NGpuBuffer CreateNUniformBuffer(uint32_t count,
                                            uint64_t size,
                                            const std::string& uniformBufferDebugName = "UniformBuffer_Unnamed") const;
            GpuBuffer CreateStorageBuffer(uint64_t size,
                                          const std::string& storageBufferDebugName = "StorageBuffer_Unnamed") const;
            NGpuBuffer CreateNStorageBuffer(uint32_t count,
                                            uint64_t size,
                                            const std::string& storageBufferDebugName = "StorageBuffer_Unnamed") const;

            // Semaphore management.
            VkSemaphore CreateSemaphore(const std::string& debugName = "Semaphore_Unnamed") const;
            void DestroySemaphore(VkSemaphore& semaphore) const;

            // Fence management.
            VkFence CreateFence(bool signaled, const std::string& debugName = "Fence_Unnamed") const;
            void DestroyFence(VkFence& fence) const;

            // Barrier utilities.
            void InsertImageMemoryBarrier(const VkCommandBuffer& commandBuffer,
                                          const VkImage& image,
                                          VkImageAspectFlags imageAspect,
                                          uint32_t baseMipLevel,
                                          uint32_t levelCount,
                                          VkPipelineStageFlags srcStage,
                                          VkPipelineStageFlags dstStage,
                                          VkImageLayout oldLayout,
                                          VkImageLayout newLayout,
                                          VkAccessFlags srcAccess,
                                          VkAccessFlags dstAccess) const;

            // Debug utilities.
            void SetDebugObjectName(VkObjectType objectType, void* objectHandle, const char* objectName) const;

            void BeginCommandLabel(const VkCommandBuffer& commandBuffer,
                                   const std::string& labelName = "CommandBeginLabel_Unnamed",
                                   const glm::vec4& labelColor = glm::vec4(1.f, 1.f, 1.f, 1.f)) const;
            void InsertCommandLabel(const VkCommandBuffer& commandBuffer,
                                    const std::string& labelName = "CommandInsertLabel_Unnamed",
                                    const glm::vec4& labelColor = glm::vec4(1.f, 1.f, 1.f, 1.f)) const;
            void EndCommandLabel(const VkCommandBuffer& commandBuffer) const;

            void BeginQueueLabel(const VkQueue& queue,
                                 const std::string& labelName = "QueueBeginLabel_Unnamed",
                                 const glm::vec4& labelColor = glm::vec4(1.f, 1.f, 1.f, 1.f)) const;
            void InsertQueueLabel(const VkQueue& queue,
                                  const std::string& labelName = "QueueInsertLabel_Unnamed",
                                  const glm::vec4& labelColor = glm::vec4(1.f, 1.f, 1.f, 1.f)) const;
            void EndQueueLabel(const VkQueue& queue) const;

        private:
            struct SwapchainSupportDetails
            {
                    SwapchainSupportDetails() : m_SurfaceCapabilities({})
                    {
                    }

                    VkSurfaceCapabilitiesKHR m_SurfaceCapabilities;
                    std::vector<VkSurfaceFormatKHR> m_SurfaceFormats;
                    std::vector<VkPresentModeKHR> m_PresentModes;
            };

            void InitializeVolk();
            void CreateInstance();
            void DestroyInstance();
            void CreateDebugMessenger();
            void DestroyDebugMessenger();
            void CreateSurface();
            void DestroySurface();
            void SelectPhysicalDevice();
            void CreateLogicalDevice();
            void DestroyLogicalDevice();
            void GetDeviceFeaturesAndProperties();
            void SetServiceDebugObjectNames();
            void CreateSwapchain();
            void DestroySwapchain();
            void CreateSwapchainImageViews();
            void DestroySwapchainImageViews();
            void CreateCommandPool();
            void DestroyCommandPool();
            void CreateMemoryAllocator();
            void DestroyMemoryAllocator();
            void CreateBindlessDescriptorPool();
            void DestroyBindlessDescriptorPool();
            void CreateBindlessDescriptorSetLayout();
            void DestroyBindlessDescriptorSetLayout();
            void AllocateBindlessDescriptorSet();
            void FreeBindlessDescriptorSet();
            void CreateCachedSamplers();
            void DestroyCachedSamplers();
            void ClearDeletionQueue();

            std::vector<const char*> GetRequiredValidationLayers() const;
            bool CheckValidationLayerSupport(const std::vector<const char*>& requestedLayers) const;
            std::vector<const char*> GetRequiredInstanceExtensions() const;
            bool CheckInstanceExtensionSupport(const std::vector<const char*>& requestedInstanceExtensions) const;
            std::vector<const char*> GetRequiredDeviceExtensions() const;
            bool CheckDeviceExtensionSupport(const VkPhysicalDevice& physicalDevice) const;
            bool AreRequiredQueueFamiliesExist(const VkPhysicalDevice& physicalDevice) const;
            bool IsDeviceSuitable(const VkPhysicalDevice& physicalDevice) const;
            uint32_t RatePhysicalDevice(const VkPhysicalDevice& physicalDevice) const;
            uint32_t GetQueueFamily(const VkPhysicalDevice& physicalDevice, VkQueueFlagBits requestedQueueFamily) const;
            uint32_t GetPresentationQueueFamily(const VkPhysicalDevice& physicalDevice) const;
            void GetSwapchainSupportDetails(const VkPhysicalDevice& physicalDevice, SwapchainSupportDetails& support) const;
            VkSurfaceFormatKHR ChooseSwapchainSurfaceFormat(
                const std::vector<VkSurfaceFormatKHR>& availableSurfaceFormats) const;
            VkPresentModeKHR ChooseSwapchainPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes) const;
            VkExtent2D ChooseSwapchainExtent(const VkSurfaceCapabilitiesKHR& capabilities) const;
            static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
                                                                VkDebugUtilsMessageTypeFlagsEXT messageType,
                                                                const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
                                                                void* pUserData);
            VkFormat GetSampledImageFormat(PixelFormat pixelFormat) const;
            void RemoveFromBindlessDescriptorSet(GpuBuffer& gpuBuffer);
            void RemoveFromBindlessDescriptorSet(GpuImage& gpuImage);
            void DestroyGpuImage(GpuImage& gpuImage) const;
            void DestroyGpuBuffer(GpuBuffer& gpuBuffer) const;
            uint32_t CalculateMipmapLevelCount(uint32_t width, uint32_t height) const;
            void GenerateMipmap(const VkCommandBuffer& commandBuffer, const GpuImage& gpuImage, uint32_t mipLevels) const;

            LoggerService& m_LoggerService;
            EventService& m_EventService;
            WindowService& m_WindowService;

            VkInstance m_Instance;
            VkDebugUtilsMessengerEXT m_DebugMessenger;
            VkSurfaceKHR m_Surface;
            VkPhysicalDevice m_PhysicalDevice;
            VkDevice m_LogicalDevice;
            uint32_t m_GraphicsQueueIndex;
            uint32_t m_PresentationQueueIndex;
            VkQueue m_GraphicsQueue;
            VkQueue m_PresentationQueue;
            VkPhysicalDeviceProperties m_DeviceProperties;
            VkPhysicalDeviceFeatures m_DeviceFeatures;
            VkExtent2D m_SwapchainExtent;
            VkSurfaceFormatKHR m_SwapchainSurfaceFormat;
            VkSwapchainKHR m_Swapchain;
            NGpuImage m_SwapchainGpuImages;
            VkCommandPool m_CommandPool;
            VmaAllocator m_Allocator;
            const uint32_t m_BindlessDescriptorCount;
            VkDescriptorPool m_BindlessDescriptorPool;
            VkDescriptorSetLayout m_BindlessDescriptorSetLayout;
            VkDescriptorSet m_BindlessDescriptorSet;
            DescriptorIndexManager m_StorageBufferIndexManager;
            DescriptorIndexManager m_UniformBufferIndexManager;
            DescriptorIndexManager m_ImageIndexManager;
            VkSampler m_NearestClampSampler;
            VkSampler m_NearestRepeatSampler;
            VkSampler m_LinearClampSampler;
            VkSampler m_LinearRepeatSampler;
            GpuDeletionQueue m_DeletionQueue;
    };
}  // namespace gce