#include "Graphics/gceGraphicsService.h"

#include <map>
#include <array>
#include <set>
#include <algorithm>
#include <array>

#include <glm/gtc/type_ptr.hpp>
#include <SDL3/SDL_vulkan.h>

#include "Core/gceException.h"
#include "Core/gceBuildType.h"
#include "Core/gcePixelFormat.h"

namespace gce
{
    GraphicsService::GraphicsService(LoggerService& loggerService, EventService& eventService, WindowService& windowService)
        : m_LoggerService(loggerService),
          m_EventService(eventService),
          m_WindowService(windowService),
          m_Instance(VK_NULL_HANDLE),
          m_DebugMessenger(VK_NULL_HANDLE),
          m_Surface(VK_NULL_HANDLE),
          m_PhysicalDevice(VK_NULL_HANDLE),
          m_LogicalDevice(VK_NULL_HANDLE),
          m_GraphicsQueueIndex(0u),
          m_PresentationQueueIndex(0u),
          m_GraphicsQueue(VK_NULL_HANDLE),
          m_PresentationQueue(VK_NULL_HANDLE),
          m_DeviceProperties({}),
          m_DeviceFeatures({}),
          m_SwapchainExtent({}),
          m_SwapchainSurfaceFormat({}),
          m_Swapchain(VK_NULL_HANDLE),
          m_CommandPool(VK_NULL_HANDLE),
          m_Allocator(VK_NULL_HANDLE),
          m_BindlessDescriptorCount(1000u),
          m_BindlessDescriptorPool(VK_NULL_HANDLE),
          m_BindlessDescriptorSetLayout(VK_NULL_HANDLE),
          m_BindlessDescriptorSet(VK_NULL_HANDLE),
          m_StorageBufferIndexManager(m_BindlessDescriptorCount),
          m_UniformBufferIndexManager(m_BindlessDescriptorCount),
          m_ImageIndexManager(m_BindlessDescriptorCount),
          m_NearestClampSampler(VK_NULL_HANDLE),
          m_NearestRepeatSampler(VK_NULL_HANDLE),
          m_LinearClampSampler(VK_NULL_HANDLE),
          m_LinearRepeatSampler(VK_NULL_HANDLE),
          m_DeletionQueue([this](GpuBuffer& gpuBuffer) { RemoveFromBindlessDescriptorSet(gpuBuffer); },
                          [this](GpuBuffer& gpuBuffer) { DestroyGpuBuffer(gpuBuffer); },
                          [this](GpuImage& gpuImage) { RemoveFromBindlessDescriptorSet(gpuImage); },
                          [this](GpuImage& gpuImage) { DestroyGpuImage(gpuImage); })
    {
    }

    void GraphicsService::Initialize()
    {
        InitializeVolk();
        CreateInstance();
        CreateDebugMessenger();
        CreateSurface();
        SelectPhysicalDevice();
        CreateLogicalDevice();
        GetDeviceFeaturesAndProperties();
        SetServiceDebugObjectNames();
        CreateSwapchain();
        CreateSwapchainImageViews();
        CreateCommandPool();
        CreateMemoryAllocator();
        CreateBindlessDescriptorPool();
        CreateBindlessDescriptorSetLayout();
        AllocateBindlessDescriptorSet();
        CreateCachedSamplers();
    }

    void GraphicsService::Shutdown()
    {
        ClearDeletionQueue();
        DestroyCachedSamplers();
        FreeBindlessDescriptorSet();
        DestroyBindlessDescriptorSetLayout();
        DestroyBindlessDescriptorPool();
        DestroyMemoryAllocator();
        DestroyCommandPool();
        DestroySwapchainImageViews();
        DestroySwapchain();
        DestroyLogicalDevice();
        DestroySurface();
        DestroyDebugMessenger();
        DestroyInstance();
    }

    VkInstance GraphicsService::GetInstance() const
    {
        return m_Instance;
    }

    VkPhysicalDevice GraphicsService::GetPhysicalDevice() const
    {
        return m_PhysicalDevice;
    }

    VkDevice GraphicsService::GetLogicalDevice() const
    {
        return m_LogicalDevice;
    }

    const VkPhysicalDeviceFeatures& GraphicsService::GetLogicalDeviceFeatures() const
    {
        return m_DeviceFeatures;
    }

    const VkPhysicalDeviceProperties& GraphicsService::GetLogicalDeviceProperties() const
    {
        return m_DeviceProperties;
    }

    VkFormat GraphicsService::FindSupportedFormatInCandidates(const std::vector<VkFormat>& candicates,
                                                              VkImageTiling imageTiling,
                                                              VkFormatFeatureFlags features) const
    {
        for (auto& candicate : candicates)
        {
            VkFormatProperties formatProperties = {};
            vkGetPhysicalDeviceFormatProperties(m_PhysicalDevice, candicate, &formatProperties);

            if ((imageTiling == VK_IMAGE_TILING_LINEAR) && ((formatProperties.linearTilingFeatures & features) == features))
            {
                return candicate;
            }
            else if ((imageTiling == VK_IMAGE_TILING_OPTIMAL) &&
                     (formatProperties.optimalTilingFeatures & features) == features)
            {
                return candicate;
            }
        }

        return VK_FORMAT_UNDEFINED;
    }

    bool GraphicsService::IsFormatSupported(VkFormat format, VkImageTiling imageTiling, VkFormatFeatureFlags features) const
    {
        VkFormatProperties formatProperties;
        vkGetPhysicalDeviceFormatProperties(m_PhysicalDevice, format, &formatProperties);

        if ((imageTiling == VK_IMAGE_TILING_LINEAR) && ((formatProperties.linearTilingFeatures & features) == features))
        {
            return true;
        }
        else if ((imageTiling == VK_IMAGE_TILING_OPTIMAL) && (formatProperties.optimalTilingFeatures & features) == features)
        {
            return true;
        }

        return false;
    }

    bool GraphicsService::CheckFormatHasDepth(VkFormat format) const
    {
        switch (format)
        {
            case VK_FORMAT_D16_UNORM:
                return true;
            case VK_FORMAT_X8_D24_UNORM_PACK32:
                return true;
            case VK_FORMAT_D32_SFLOAT:
                return true;
            case VK_FORMAT_D16_UNORM_S8_UINT:
                return true;
            case VK_FORMAT_D24_UNORM_S8_UINT:
                return true;
            case VK_FORMAT_D32_SFLOAT_S8_UINT:
                return true;
            default:
                return false;
        }
    }

    bool GraphicsService::CheckFormatHasStencil(VkFormat format) const
    {
        switch (format)
        {
            case VK_FORMAT_S8_UINT:
                return true;
            case VK_FORMAT_D16_UNORM_S8_UINT:
                return true;
            case VK_FORMAT_D24_UNORM_S8_UINT:
                return true;
            case VK_FORMAT_D32_SFLOAT_S8_UINT:
                return true;
            default:
                return false;
        }
    }

    uint32_t GraphicsService::GetGraphicsQueueIndex() const
    {
        return m_GraphicsQueueIndex;
    }

    VkQueue GraphicsService::GetGraphicsQueue() const
    {
        return m_GraphicsQueue;
    }

    uint32_t GraphicsService::GetPresentationQueueIndex() const
    {
        return m_PresentationQueueIndex;
    }

    VkQueue GraphicsService::GetPresentationQueue() const
    {
        return m_PresentationQueue;
    }

    VkSwapchainKHR GraphicsService::GetSwapchain() const
    {
        return m_Swapchain;
    }

    const GpuImage& GraphicsService::GetSwapchainGpuImage(uint32_t imageIndex) const
    {
        return m_SwapchainGpuImages[imageIndex];
    }

    VkExtent2D GraphicsService::GetSwapchainExtent() const
    {
        return m_SwapchainExtent;
    }

    VkFormat GraphicsService::GetSwapchainFormat() const
    {
        return m_SwapchainSurfaceFormat.format;
    }

    uint32_t GraphicsService::GetSwapchainImageCount() const
    {
        return m_SwapchainGpuImages.Size();
    }

    VkSwapchainKHR GraphicsService::RecreateSwapchain(const std::function<void()>& onResourcesDestroy,
                                                      const std::function<void()>& onResourcesCreate)
    {
        SwapchainSupportDetails swapchainSupportDetails{};
        GetSwapchainSupportDetails(m_PhysicalDevice, swapchainSupportDetails);
        VkExtent2D extent = ChooseSwapchainExtent(swapchainSupportDetails.m_SurfaceCapabilities);

        while (extent.width == 0 || extent.height == 0)
        {
            m_EventService.WaitEvents();

            GetSwapchainSupportDetails(m_PhysicalDevice, swapchainSupportDetails);
            extent = ChooseSwapchainExtent(swapchainSupportDetails.m_SurfaceCapabilities);
        }

        vkDeviceWaitIdle(m_LogicalDevice);

        onResourcesDestroy();
        DestroySwapchainImageViews();
        DestroySwapchain();

        CreateSwapchain();
        CreateSwapchainImageViews();
        onResourcesCreate();

        return m_Swapchain;
    };

    VkDescriptorPool GraphicsService::CreateDescriptorPool(const VkDescriptorPoolCreateInfo& descriptorPoolCreateInfo,
                                                           const std::string& debugName) const
    {
        VkDescriptorPool descriptorPool = VK_NULL_HANDLE;

        if (vkCreateDescriptorPool(m_LogicalDevice, &descriptorPoolCreateInfo, nullptr, &descriptorPool) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create descriptor pool.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_DESCRIPTOR_POOL, descriptorPool, debugName.c_str());

        return descriptorPool;
    }

    void GraphicsService::DestroyDescriptorPool(VkDescriptorPool& descriptorPool) const
    {
        vkDestroyDescriptorPool(m_LogicalDevice, descriptorPool, nullptr);
        descriptorPool = VK_NULL_HANDLE;
    }

    VkDescriptorSetLayout GraphicsService::GetBindlessDescriptorSetLayout() const
    {
        return m_BindlessDescriptorSetLayout;
    }

    VkDescriptorSet GraphicsService::GetBindlessDescriptorSet() const
    {
        return m_BindlessDescriptorSet;
    }

    void GraphicsService::UpdateStorageBufferBindlessDescriptorSet(GpuBuffer& gpuBuffer)
    {
        if (gpuBuffer.m_Handle != BindlessHandle::Invalid)
        {
            m_LoggerService.Warning("Gpu buffer already exist in descriptor set.");
            return;
        }

        if (!m_StorageBufferIndexManager.IsIndexAvailable())
        {
            m_LoggerService.Error("Bindless descriptor set for storage buffers is full.");
            GCE_THROW_EXCEPTION;
        }

        uint32_t handle = m_StorageBufferIndexManager.AllocateIndex().value();

        VkDescriptorBufferInfo bufferInfo = {};
        bufferInfo.buffer = gpuBuffer.m_Buffer;
        bufferInfo.offset = static_cast<uint64_t>(0u);
        bufferInfo.range = VK_WHOLE_SIZE;

        const uint32_t storageBufferBinding = 0u;

        VkWriteDescriptorSet write = {};
        write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.pNext = nullptr;
        write.descriptorCount = 1u;
        write.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        write.dstArrayElement = handle;
        write.dstBinding = storageBufferBinding;
        write.dstSet = m_BindlessDescriptorSet;
        write.pImageInfo = nullptr;
        write.pTexelBufferView = nullptr;
        write.pBufferInfo = &bufferInfo;

        vkUpdateDescriptorSets(m_LogicalDevice, 1u, &write, 0u, nullptr);

        gpuBuffer.m_Handle = static_cast<BindlessHandle>(handle);
        gpuBuffer.m_BindlessType = BindlessBufferType::Storage;
    }

    void GraphicsService::UpdateUniformBufferBindlessDescriptorSet(GpuBuffer& gpuBuffer)
    {
        if (gpuBuffer.m_Handle != BindlessHandle::Invalid)
        {
            m_LoggerService.Warning("Gpu buffer already exist in descriptor set.");
            return;
        }

        if (!m_UniformBufferIndexManager.IsIndexAvailable())
        {
            m_LoggerService.Error("Bindless descriptor set for uniform buffers is full.");
            GCE_THROW_EXCEPTION;
        }

        uint32_t handle = m_UniformBufferIndexManager.AllocateIndex().value();

        VkDescriptorBufferInfo bufferInfo = {};
        bufferInfo.buffer = gpuBuffer.m_Buffer;
        bufferInfo.offset = static_cast<uint64_t>(0u);
        bufferInfo.range = VK_WHOLE_SIZE;

        const uint32_t uniformBufferBinding = 1u;

        VkWriteDescriptorSet write = {};
        write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.pNext = nullptr;
        write.descriptorCount = 1u;
        write.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        write.dstArrayElement = handle;
        write.dstBinding = uniformBufferBinding;
        write.dstSet = m_BindlessDescriptorSet;
        write.pImageInfo = nullptr;
        write.pTexelBufferView = nullptr;
        write.pBufferInfo = &bufferInfo;

        vkUpdateDescriptorSets(m_LogicalDevice, 1u, &write, 0u, nullptr);

        gpuBuffer.m_Handle = static_cast<BindlessHandle>(handle);
        gpuBuffer.m_BindlessType = BindlessBufferType::Uniform;
    }

    void GraphicsService::UpdateImageBindlessDescriptorSet(GpuImage& gpuImage, const VkSampler& sampler)
    {
        if (gpuImage.m_Handle != BindlessHandle::Invalid)
        {
            m_LoggerService.Warning("Gpu image already exist in descriptor set.");
            return;
        }

        if (!m_ImageIndexManager.IsIndexAvailable())
        {
            m_LoggerService.Error("Bindless descriptor set for gpu images is full.");
            GCE_THROW_EXCEPTION;
        }

        uint32_t handle = m_ImageIndexManager.AllocateIndex().value();

        VkDescriptorImageInfo imageInfo = {};
        imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        imageInfo.imageView = gpuImage.m_FullImageView;
        imageInfo.sampler = sampler;

        const uint32_t imageBinding = 2u;

        VkWriteDescriptorSet write = {};
        write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.pNext = nullptr;
        write.descriptorCount = 1u;
        write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        write.dstArrayElement = handle;
        write.dstBinding = imageBinding;
        write.dstSet = m_BindlessDescriptorSet;
        write.pImageInfo = &imageInfo;
        write.pTexelBufferView = nullptr;
        write.pBufferInfo = nullptr;

        vkUpdateDescriptorSets(m_LogicalDevice, 1u, &write, 0u, nullptr);

        gpuImage.m_Handle = static_cast<BindlessHandle>(handle);
    }

    void GraphicsService::UpdateImageBindlessDescriptorSet(GpuImage& gpuImage)
    {
        UpdateImageBindlessDescriptorSet(gpuImage, m_LinearRepeatSampler);
    }

    VkCommandBuffer GraphicsService::AllocateCommandBuffer(const std::string& debugName) const
    {
        VkCommandBuffer commandBuffer = VK_NULL_HANDLE;

        VkCommandBufferAllocateInfo allocateInfo = {};
        allocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        allocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        allocateInfo.commandBufferCount = 1u;
        allocateInfo.commandPool = m_CommandPool;
        allocateInfo.pNext = nullptr;

        if (vkAllocateCommandBuffers(m_LogicalDevice, &allocateInfo, &commandBuffer) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not allocate command buffer");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_COMMAND_BUFFER, commandBuffer, debugName.c_str());

        return commandBuffer;
    }

    void GraphicsService::FreeCommandBuffer(VkCommandBuffer& commandBuffer) const
    {
        vkFreeCommandBuffers(m_LogicalDevice, m_CommandPool, 1u, &commandBuffer);
        commandBuffer = VK_NULL_HANDLE;
    }

    VkShaderModule GraphicsService::CreateShaderModule(const std::vector<uint32_t>& binary, const std::string& debugName) const
    {
        VkShaderModule shaderModule = VK_NULL_HANDLE;

        VkShaderModuleCreateInfo shaderModuleCreateInfo = {};
        shaderModuleCreateInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        shaderModuleCreateInfo.codeSize = binary.size() * sizeof(uint32_t);
        shaderModuleCreateInfo.pCode = binary.data();
        shaderModuleCreateInfo.flags = 0u;
        shaderModuleCreateInfo.pNext = 0u;

        if (vkCreateShaderModule(m_LogicalDevice, &shaderModuleCreateInfo, nullptr, &shaderModule) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create shader module from binary.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_SHADER_MODULE, shaderModule, debugName.c_str());

        return shaderModule;
    }

    void GraphicsService::DestroyShaderModule(VkShaderModule& shaderModule) const
    {
        vkDestroyShaderModule(m_LogicalDevice, shaderModule, nullptr);
        shaderModule = VK_NULL_HANDLE;
    }

    VkPipelineShaderStageCreateInfo GraphicsService::CreateShaderStage(const VkShaderModule& shaderModule,
                                                                       VkShaderStageFlagBits shaderStage) const
    {
        VkPipelineShaderStageCreateInfo shaderStageCreateInfo = {};
        shaderStageCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        shaderStageCreateInfo.pNext = nullptr;
        shaderStageCreateInfo.flags = 0u;
        shaderStageCreateInfo.module = shaderModule;
        shaderStageCreateInfo.pName = "main";
        shaderStageCreateInfo.stage = shaderStage;
        shaderStageCreateInfo.pSpecializationInfo = nullptr;

        return shaderStageCreateInfo;
    }

    void GraphicsService::CreateShaderStages(const VkShaderModule& vertexShaderModule,
                                             const VkShaderModule& fragmentShaderModule,
                                             std::vector<VkPipelineShaderStageCreateInfo>& shaderStages) const
    {
        shaderStages.reserve(2u);

        shaderStages.push_back(CreateShaderStage(vertexShaderModule, VK_SHADER_STAGE_VERTEX_BIT));
        shaderStages.push_back(CreateShaderStage(fragmentShaderModule, VK_SHADER_STAGE_FRAGMENT_BIT));
    }

    void GraphicsService::CreateShaderStages(const VkShaderModule& vertexShaderModule,
                                             const VkShaderModule& geometryShaderModule,
                                             const VkShaderModule& fragmentShaderModule,
                                             std::vector<VkPipelineShaderStageCreateInfo>& shaderStages) const
    {
        shaderStages.reserve(3u);

        shaderStages.push_back(CreateShaderStage(vertexShaderModule, VK_SHADER_STAGE_VERTEX_BIT));
        shaderStages.push_back(CreateShaderStage(geometryShaderModule, VK_SHADER_STAGE_GEOMETRY_BIT));
        shaderStages.push_back(CreateShaderStage(fragmentShaderModule, VK_SHADER_STAGE_FRAGMENT_BIT));
    }

    VkPipelineLayout GraphicsService::CreatePipelineLayout(const VkPipelineLayoutCreateInfo& pipelineLayoutCreateInfo,
                                                           const std::string& debugName) const
    {
        VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;

        if (vkCreatePipelineLayout(m_LogicalDevice, &pipelineLayoutCreateInfo, nullptr, &pipelineLayout) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create pipeline layout.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_PIPELINE_LAYOUT, pipelineLayout, debugName.c_str());

        return pipelineLayout;
    }

    void GraphicsService::DestroyPipelineLayout(VkPipelineLayout& pipelineLayout) const
    {
        vkDestroyPipelineLayout(m_LogicalDevice, pipelineLayout, nullptr);
        pipelineLayout = VK_NULL_HANDLE;
    }

    VkPipeline GraphicsService::CreateGraphicsPipeline(const VkGraphicsPipelineCreateInfo& graphicsPipelineCreateInfo,
                                                       const std::string& debugName) const
    {
        VkPipeline graphicsPipeline = VK_NULL_HANDLE;

        if (vkCreateGraphicsPipelines(m_LogicalDevice, nullptr, 1u, &graphicsPipelineCreateInfo, nullptr, &graphicsPipeline) !=
            VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create graphics pipeline.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_PIPELINE, graphicsPipeline, debugName.c_str());

        return graphicsPipeline;
    }

    void GraphicsService::DestroyGraphicsPipeline(VkPipeline& pipeline) const
    {
        vkDestroyPipeline(m_LogicalDevice, pipeline, nullptr);
        pipeline = VK_NULL_HANDLE;
    }

    VkSampler GraphicsService::GetNearestClampSampler() const
    {
        return m_NearestClampSampler;
    }

    VkSampler GraphicsService::GetNearestRepeatSampler() const
    {
        return m_NearestRepeatSampler;
    }

    VkSampler GraphicsService::GetLinearClampSampler() const
    {
        return m_LinearClampSampler;
    }

    VkSampler GraphicsService::GetLinearRepeatSampler() const
    {
        return m_LinearRepeatSampler;
    }

    VkSampler GraphicsService::CreateSampler(VkSamplerAddressMode addressMode,
                                             VkFilter minFilter,
                                             VkFilter magFilter,
                                             float minLod,
                                             float maxLod,
                                             const std::string& debugName) const
    {
        VkSampler sampler = VK_NULL_HANDLE;

        VkSamplerCreateInfo samplerCreateInfo = {};
        samplerCreateInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
        samplerCreateInfo.pNext = nullptr;
        samplerCreateInfo.flags = 0u;
        samplerCreateInfo.magFilter = magFilter;
        samplerCreateInfo.minFilter = minFilter;
        samplerCreateInfo.addressModeU = addressMode;
        samplerCreateInfo.addressModeV = addressMode;
        samplerCreateInfo.addressModeW = addressMode;
        samplerCreateInfo.anisotropyEnable = VK_TRUE;
        samplerCreateInfo.maxAnisotropy = m_DeviceProperties.limits.maxSamplerAnisotropy;
        samplerCreateInfo.borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE;
        samplerCreateInfo.unnormalizedCoordinates = VK_FALSE;
        samplerCreateInfo.compareEnable = VK_FALSE;
        samplerCreateInfo.compareOp = VK_COMPARE_OP_ALWAYS;
        samplerCreateInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
        samplerCreateInfo.mipLodBias = 0.f;
        samplerCreateInfo.minLod = minLod;
        samplerCreateInfo.maxLod = maxLod;

        if (vkCreateSampler(m_LogicalDevice, &samplerCreateInfo, nullptr, &sampler) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create sampler.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_SAMPLER, sampler, debugName.c_str());

        return sampler;
    }

    void GraphicsService::DestroySampler(VkSampler& sampler) const
    {
        vkDestroySampler(m_LogicalDevice, sampler, nullptr);
        sampler = VK_NULL_HANDLE;
    }

    void GraphicsService::ExecuteQueuedDeletionOperations()
    {
        if (!m_DeletionQueue.IsDeletionDelayAmountExplicitlySet())
        {
            m_LoggerService.Warning(
                "Deletion queue's delay frame amount is not set explicitly, which may lead to undefined behavior or GPU "
                "crashes. It is recommended to explicitly set a delay to avoid potential issues.");
        }

        m_DeletionQueue.ExecuteQueuedDeletionOperations();
    }

    void GraphicsService::SetDeletionDelayAmountInFrames(uint32_t delayAmountInFrames)
    {
        m_DeletionQueue.SetDeletionDelayAmountInFrames(delayAmountInFrames);
    }

    void GraphicsService::QueueBufferDeletion(GpuBuffer& gpuBuffer)
    {
        m_DeletionQueue.QueueBufferDeletion(gpuBuffer);
    }

    void GraphicsService::QueueNBufferDeletion(NGpuBuffer& nGpuBuffer)
    {
        m_DeletionQueue.QueueNBufferDeletion(nGpuBuffer);
    }

    void GraphicsService::QueueImageDeletion(GpuImage& gpuImage)
    {
        m_DeletionQueue.QueueImageDeletion(gpuImage);
    }

    void GraphicsService::QueueNImageDeletion(NGpuImage& nGpuImage)
    {
        m_DeletionQueue.QueueNImageDeletion(nGpuImage);
    }

    GpuImage GraphicsService::CreateGpuImage(uint32_t width,
                                             uint32_t height,
                                             VkFormat format,
                                             uint32_t mipLevels,
                                             VkImageUsageFlags usage,
                                             VkImageAspectFlags imageAspect,
                                             const std::string& imageDebugName,
                                             const std::string& imageViewDebugName) const
    {
        GpuImage gpuImage;
        gpuImage.m_ImageSize.x = width;
        gpuImage.m_ImageSize.y = height;

        VkImageCreateInfo imageCreateInfo = {};
        imageCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        imageCreateInfo.imageType = VK_IMAGE_TYPE_2D;
        imageCreateInfo.extent.width = width;
        imageCreateInfo.extent.height = height;
        imageCreateInfo.extent.depth = 1u;
        imageCreateInfo.format = format;
        imageCreateInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        imageCreateInfo.arrayLayers = 1u;
        imageCreateInfo.mipLevels = mipLevels;
        imageCreateInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        imageCreateInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        imageCreateInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        imageCreateInfo.usage = usage;
        imageCreateInfo.flags = 0u;
        imageCreateInfo.pNext = nullptr;

        VmaAllocationCreateInfo allocationCreateInfo = {};
        allocationCreateInfo.usage = VMA_MEMORY_USAGE_AUTO;
        VmaAllocationInfo allocationInfo = {};

        if (vmaCreateImage(m_Allocator, &imageCreateInfo, &allocationCreateInfo, &gpuImage.m_Image, &gpuImage.m_Allocation,
                           &allocationInfo) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create gpu image.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_IMAGE, gpuImage.m_Image, imageDebugName.c_str());

        gpuImage.m_FullImageView = CreateImageView(gpuImage.m_Image, format, mipLevels, imageAspect, imageViewDebugName);

        return gpuImage;
    }

    NGpuImage GraphicsService::CreateNGpuImage(uint32_t count,
                                               uint32_t width,
                                               uint32_t height,
                                               VkFormat format,
                                               uint32_t mipLevels,
                                               VkImageUsageFlags usage,
                                               VkImageAspectFlags imageAspect,
                                               const std::string& imageDebugName,
                                               const std::string& imageViewDebugName) const
    {
        if (count < 1u)
        {
            m_LoggerService.Error("Could not create NGpuImages with count {}.", count);
            GCE_THROW_EXCEPTION;
        }

        NGpuImage nGpuImage(count);

        for (uint32_t i = 0; i < count; i++)
        {
            std::string indexString = std::to_string(i);

            nGpuImage[i] = CreateGpuImage(width, height, format, mipLevels, usage, imageAspect, imageDebugName + indexString,
                                          imageViewDebugName + indexString);
        }

        return nGpuImage;
    }

    GpuImage GraphicsService::CreateSampledGpuImage(const CpuImage& cpuImage,
                                                    bool generateMipmaps,
                                                    const std::string& imageDebugName,
                                                    const std::string& imageViewDebugName,
                                                    const std::string& stagingBufferDebugName) const
    {
        GpuBuffer stagingBuffer = CreateStagingBuffer(cpuImage.GetCpuBufferView(), stagingBufferDebugName);

        uint32_t width = static_cast<uint32_t>(cpuImage.GetSize().x);
        uint32_t height = static_cast<uint32_t>(cpuImage.GetSize().y);
        VkFormat format = GetSampledImageFormat(cpuImage.GetPixelFormat());
        uint32_t mipLevels = generateMipmaps ? CalculateMipmapLevelCount(width, height) : 1u;

        VkImageUsageFlags imageUsageFlags = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        if (generateMipmaps)
        {
            imageUsageFlags |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
        }

        GpuImage sampledImage = CreateGpuImage(width, height, format, mipLevels, imageUsageFlags, VK_IMAGE_ASPECT_COLOR_BIT,
                                               imageDebugName, imageViewDebugName);

        VkCommandBuffer commandBuffer = BeginOneTimeCommandBuffer();

        InsertImageMemoryBarrier(commandBuffer, sampledImage.m_Image, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                                 VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
                                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0u, VK_ACCESS_TRANSFER_WRITE_BIT);

        VkBufferImageCopy region = {};
        region.bufferOffset = 0u;
        region.bufferRowLength = 0u;
        region.bufferImageHeight = 0u;
        region.imageExtent.width = width;
        region.imageExtent.height = height;
        region.imageExtent.depth = 1u;
        region.imageOffset.x = 0;
        region.imageOffset.y = 0;
        region.imageOffset.z = 0;
        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.layerCount = 1u;
        region.imageSubresource.baseArrayLayer = 0u;
        region.imageSubresource.mipLevel = 0u;

        vkCmdCopyBufferToImage(commandBuffer, stagingBuffer.m_Buffer, sampledImage.m_Image,
                               VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1u, &region);

        if (generateMipmaps)
        {
            GenerateMipmap(commandBuffer, sampledImage, mipLevels);

            InsertImageMemoryBarrier(commandBuffer, sampledImage.m_Image, VK_IMAGE_ASPECT_COLOR_BIT, 0, VK_REMAINING_MIP_LEVELS,
                                     VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                                     VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                                     VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT);
        }
        else
        {
            InsertImageMemoryBarrier(commandBuffer, sampledImage.m_Image, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                                     VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                                     VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                                     VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT);
        }

        EndOneTimeCommandBuffer(commandBuffer);

        DestroyGpuBuffer(stagingBuffer);

        return sampledImage;
    }

    void GraphicsService::BlitGpuImageToGpuImage(const VkCommandBuffer& commandBuffer,
                                                 const GpuImage& srcGpuImage,
                                                 const GpuImage& dstGpuImage) const
    {
        VkImageBlit region{};
        region.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.srcSubresource.mipLevel = 0;
        region.srcSubresource.baseArrayLayer = 0;
        region.srcSubresource.layerCount = 1;
        region.srcOffsets[0] = {0, 0, 0};
        region.srcOffsets[1] = {static_cast<int32_t>(srcGpuImage.m_ImageSize.x),
                                static_cast<int32_t>(srcGpuImage.m_ImageSize.y), 1};
        region.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.dstSubresource.mipLevel = 0;
        region.dstSubresource.baseArrayLayer = 0;
        region.dstSubresource.layerCount = 1;
        region.dstOffsets[0] = {0, 0, 0};
        region.dstOffsets[1] = {static_cast<int32_t>(dstGpuImage.m_ImageSize.x),
                                static_cast<int32_t>(dstGpuImage.m_ImageSize.y), 1};

        vkCmdBlitImage(commandBuffer, srcGpuImage.m_Image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dstGpuImage.m_Image,
                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1u, &region, VK_FILTER_LINEAR);
    }

    void GraphicsService::CopyGpuImageToGpuImage(const VkCommandBuffer& commandBuffer,
                                                 const GpuImage& srcGpuImage,
                                                 const GpuImage& dstGpuImage) const
    {
        VkImageCopy region{};

        region.srcOffset = {0, 0, 0};
        region.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.srcSubresource.layerCount = 1u;
        region.srcSubresource.baseArrayLayer = 0u;
        region.srcSubresource.mipLevel = 0u;
        region.extent.width = srcGpuImage.m_ImageSize.x;
        region.extent.height = srcGpuImage.m_ImageSize.y;
        region.extent.depth = 1u;
        region.dstOffset = {0, 0, 0};
        region.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.dstSubresource.layerCount = 1u;
        region.dstSubresource.baseArrayLayer = 0u;
        region.dstSubresource.mipLevel = 0u;

        vkCmdCopyImage(commandBuffer, srcGpuImage.m_Image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dstGpuImage.m_Image,
                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1u, &region);
    }

    void GraphicsService::CopyGpuImageToGpuBuffer(const VkCommandBuffer& commandBuffer,
                                                  const GpuImage& srcGpuImage,
                                                  const GpuBuffer& dstGpuBuffer) const
    {
        VkBufferImageCopy region{};

        region.imageOffset = {0, 0, 0};
        region.imageExtent.width = srcGpuImage.m_ImageSize.x;
        region.imageExtent.height = srcGpuImage.m_ImageSize.y;
        region.imageExtent.depth = 1u;
        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.layerCount = 1u;
        region.imageSubresource.baseArrayLayer = 0u;
        region.imageSubresource.mipLevel = 0u;
        region.bufferOffset = 0;
        region.bufferRowLength = 0;
        region.bufferImageHeight = 0;

        vkCmdCopyImageToBuffer(commandBuffer, srcGpuImage.m_Image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dstGpuBuffer.m_Buffer,
                               1u, &region);
    }

    VkImageView GraphicsService::CreateImageView(const VkImage& image,
                                                 VkFormat format,
                                                 uint32_t mipLevels,
                                                 VkImageAspectFlags imageAspect,
                                                 const std::string& debugName) const
    {
        VkImageView imageView = VK_NULL_HANDLE;

        VkImageViewCreateInfo imageViewCreateInfo = {};
        imageViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        imageViewCreateInfo.pNext = nullptr;
        imageViewCreateInfo.flags = 0u;
        imageViewCreateInfo.image = image;
        imageViewCreateInfo.format = format;
        imageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        imageViewCreateInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewCreateInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewCreateInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewCreateInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewCreateInfo.subresourceRange.aspectMask = imageAspect;
        imageViewCreateInfo.subresourceRange.layerCount = 1u;
        imageViewCreateInfo.subresourceRange.baseArrayLayer = 0u;
        imageViewCreateInfo.subresourceRange.levelCount = mipLevels;
        imageViewCreateInfo.subresourceRange.baseMipLevel = 0u;

        if (vkCreateImageView(m_LogicalDevice, &imageViewCreateInfo, nullptr, &imageView) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create image view.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_IMAGE_VIEW, imageView, debugName.c_str());

        return imageView;
    }

    void GraphicsService::DestroyImageView(VkImageView& imageView) const
    {
        vkDestroyImageView(m_LogicalDevice, imageView, nullptr);
        imageView = VK_NULL_HANDLE;
    }

    GpuBuffer GraphicsService::CreateGpuBuffer(uint64_t size,
                                               VkBufferUsageFlags bufferUsage,
                                               VmaAllocationCreateFlags allocationCreateFlags,
                                               const std::string& debugName) const
    {
        GpuBuffer gpuBuffer;

        VkBufferCreateInfo bufferCreateInfo = {};
        bufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferCreateInfo.pNext = nullptr;
        bufferCreateInfo.size = size;
        bufferCreateInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        bufferCreateInfo.usage = bufferUsage;

        VmaAllocationCreateInfo allocationCreateInfo = {};
        allocationCreateInfo.usage = VMA_MEMORY_USAGE_AUTO;
        allocationCreateInfo.flags = allocationCreateFlags;

        if (vmaCreateBuffer(m_Allocator, &bufferCreateInfo, &allocationCreateInfo, &gpuBuffer.m_Buffer, &gpuBuffer.m_Allocation,
                            &gpuBuffer.m_AllocationInfo) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create gpu buffer.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_BUFFER, gpuBuffer.m_Buffer, debugName.c_str());

        return gpuBuffer;
    }

    GpuBuffer GraphicsService::CreateStagingBuffer(const CpuBufferView& buffer, const std::string& debugName) const
    {
        GpuBuffer stagingBuffer = CreateGpuBuffer(buffer.GetSizeInBytes(), VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                                                  VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT, debugName);

        void* address = nullptr;
        vmaMapMemory(m_Allocator, stagingBuffer.m_Allocation, &address);

        if (buffer.GetData() == nullptr)
        {
            std::memset(address, 0u, buffer.GetSizeInBytes());
        }
        else
        {
            std::memcpy(address, buffer.GetData(), buffer.GetSizeInBytes());
        }

        vmaUnmapMemory(m_Allocator, stagingBuffer.m_Allocation);

        return stagingBuffer;
    }

    GpuBuffer GraphicsService::CreateVertexBuffer(const CpuBufferView& buffer,
                                                  const std::string& vertexBufferDebugName,
                                                  const std::string& stagingBufferDebugName) const
    {
        GpuBuffer stagingBuffer = CreateStagingBuffer(buffer, stagingBufferDebugName);
        GpuBuffer vertexBuffer =
            CreateGpuBuffer(buffer.GetSizeInBytes(), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, 0u,
                            vertexBufferDebugName);

        VkCommandBuffer commandBuffer = BeginOneTimeCommandBuffer();

        VkBufferCopy region = {};
        region.srcOffset = 0u;
        region.dstOffset = 0u;
        region.size = buffer.GetSizeInBytes();

        vkCmdCopyBuffer(commandBuffer, stagingBuffer.m_Buffer, vertexBuffer.m_Buffer, 1u, &region);

        EndOneTimeCommandBuffer(commandBuffer);

        DestroyGpuBuffer(stagingBuffer);

        return vertexBuffer;
    }

    GpuBuffer GraphicsService::CreateIndexBuffer(const CpuBufferView& buffer,
                                                 const std::string& indexBufferDebugName,
                                                 const std::string& stagingBufferDebugName) const
    {
        GpuBuffer stagingBuffer = CreateStagingBuffer(buffer, stagingBufferDebugName);
        GpuBuffer indexBuffer =
            CreateGpuBuffer(buffer.GetSizeInBytes(), VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, 0u,
                            indexBufferDebugName);

        VkCommandBuffer commandBuffer = BeginOneTimeCommandBuffer();

        VkBufferCopy region = {};
        region.srcOffset = 0u;
        region.dstOffset = 0u;
        region.size = buffer.GetSizeInBytes();

        vkCmdCopyBuffer(commandBuffer, stagingBuffer.m_Buffer, indexBuffer.m_Buffer, 1u, &region);

        EndOneTimeCommandBuffer(commandBuffer);

        DestroyGpuBuffer(stagingBuffer);

        return indexBuffer;
    }

    GpuBuffer GraphicsService::CreateUniformBuffer(uint64_t size, const std::string& uniformBufferDebugName) const
    {
        return CreateGpuBuffer(size, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                               VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
                               uniformBufferDebugName);
    }

    NGpuBuffer GraphicsService::CreateNUniformBuffer(uint32_t count,
                                                     uint64_t size,
                                                     const std::string& uniformBufferDebugName) const
    {
        if (count < 1u)
        {
            m_LoggerService.Error("Could not create NGpuBuffers with count {}.", count);
            GCE_THROW_EXCEPTION;
        }

        NGpuBuffer nGpuBuffer(count);

        for (uint32_t i = 0; i < count; i++)
        {
            nGpuBuffer[i] = CreateUniformBuffer(size, uniformBufferDebugName + std::to_string(i));
        }

        return nGpuBuffer;
    }

    GpuBuffer GraphicsService::CreateStorageBuffer(uint64_t size, const std::string& storageBufferDebugName) const
    {
        return CreateGpuBuffer(size, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
                               VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
                               storageBufferDebugName);
    }

    NGpuBuffer GraphicsService::CreateNStorageBuffer(uint32_t count,
                                                     uint64_t size,
                                                     const std::string& storageBufferDebugName) const
    {
        if (count < 1u)
        {
            m_LoggerService.Error("Could not create NGpuBuffers with count {}.", count);
            GCE_THROW_EXCEPTION;
        }

        NGpuBuffer nGpuBuffer(count);

        for (uint32_t i = 0; i < count; i++)
        {
            nGpuBuffer[i] = CreateStorageBuffer(size, storageBufferDebugName + std::to_string(i));
        }

        return nGpuBuffer;
    }

    VkSemaphore GraphicsService::CreateSemaphore(const std::string& debugName) const
    {
        VkSemaphore semaphore = VK_NULL_HANDLE;

        VkSemaphoreCreateInfo semaphoreCreateInfo = {};
        semaphoreCreateInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        semaphoreCreateInfo.flags = 0u;
        semaphoreCreateInfo.pNext = nullptr;

        if (vkCreateSemaphore(m_LogicalDevice, &semaphoreCreateInfo, nullptr, &semaphore) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create semaphore");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_SEMAPHORE, semaphore, debugName.c_str());

        return semaphore;
    }

    void GraphicsService::DestroySemaphore(VkSemaphore& semaphore) const
    {
        vkDestroySemaphore(m_LogicalDevice, semaphore, nullptr);
        semaphore = VK_NULL_HANDLE;
    }

    VkFence GraphicsService::CreateFence(bool signaled, const std::string& debugName) const
    {
        VkFence fence = VK_NULL_HANDLE;

        VkFenceCreateInfo fenceCreateInfo = {};
        fenceCreateInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fenceCreateInfo.flags = signaled ? VK_FENCE_CREATE_SIGNALED_BIT : 0;
        fenceCreateInfo.pNext = nullptr;

        if (vkCreateFence(m_LogicalDevice, &fenceCreateInfo, nullptr, &fence) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create fence.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_FENCE, fence, debugName.c_str());

        return fence;
    }

    void GraphicsService::DestroyFence(VkFence& fence) const
    {
        vkDestroyFence(m_LogicalDevice, fence, nullptr);
        fence = VK_NULL_HANDLE;
    }

    void GraphicsService::InsertImageMemoryBarrier(const VkCommandBuffer& commandBuffer,
                                                   const VkImage& image,
                                                   VkImageAspectFlags imageAspect,
                                                   uint32_t baseMipLevel,
                                                   uint32_t levelCount,
                                                   VkPipelineStageFlags srcStage,
                                                   VkPipelineStageFlags dstStage,
                                                   VkImageLayout oldLayout,
                                                   VkImageLayout newLayout,
                                                   VkAccessFlags srcAccess,
                                                   VkAccessFlags dstAccess) const
    {
        VkImageMemoryBarrier imageMemoryBarrier = {};
        imageMemoryBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        imageMemoryBarrier.image = image;
        imageMemoryBarrier.oldLayout = oldLayout;
        imageMemoryBarrier.newLayout = newLayout;
        imageMemoryBarrier.srcAccessMask = srcAccess;
        imageMemoryBarrier.dstAccessMask = dstAccess;
        imageMemoryBarrier.subresourceRange.aspectMask = imageAspect;
        imageMemoryBarrier.subresourceRange.layerCount = 1u;
        imageMemoryBarrier.subresourceRange.levelCount = levelCount;
        imageMemoryBarrier.subresourceRange.baseArrayLayer = 0u;
        imageMemoryBarrier.subresourceRange.baseMipLevel = baseMipLevel;
        imageMemoryBarrier.pNext = nullptr;

        vkCmdPipelineBarrier(commandBuffer, srcStage, dstStage, 0u, 0u, nullptr, 0u, nullptr, 1u, &imageMemoryBarrier);
    }

#pragma region DEBUG_UTILS_METHODS

#if GCE_BUILD_TYPE_DEBUG == 1

    void GraphicsService::SetDebugObjectName(VkObjectType objectType, void* objectHandle, const char* objectName) const
    {
        VkDebugUtilsObjectNameInfoEXT objectNameInfo = {};
        objectNameInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT;
        objectNameInfo.objectType = objectType;
        objectNameInfo.objectHandle = reinterpret_cast<uint64_t>(objectHandle);
        objectNameInfo.pObjectName = objectName;
        objectNameInfo.pNext = nullptr;

        if (vkSetDebugUtilsObjectNameEXT(m_LogicalDevice, &objectNameInfo) != VK_SUCCESS)
        {
            m_LoggerService.Warning("Failed to set debug name for object: {} as {}.", reinterpret_cast<uint64_t>(objectHandle),
                                    objectName);
        }
    }

    void GraphicsService::BeginCommandLabel(const VkCommandBuffer& commandBuffer,
                                            const std::string& labelName,
                                            const glm::vec4& labelColor) const
    {
        VkDebugUtilsLabelEXT label = {};
        label.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT;
        label.pNext = nullptr;
        label.pLabelName = labelName.c_str();
        std::memcpy(label.color, glm::value_ptr(labelColor), sizeof(glm::vec4));

        vkCmdBeginDebugUtilsLabelEXT(commandBuffer, &label);
    }

    void GraphicsService::InsertCommandLabel(const VkCommandBuffer& commandBuffer,
                                             const std::string& labelName,
                                             const glm::vec4& labelColor) const
    {
        VkDebugUtilsLabelEXT label = {};
        label.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT;
        label.pNext = nullptr;
        label.pLabelName = labelName.c_str();
        std::memcpy(label.color, glm::value_ptr(labelColor), sizeof(glm::vec4));

        vkCmdInsertDebugUtilsLabelEXT(commandBuffer, &label);
    }

    void GraphicsService::EndCommandLabel(const VkCommandBuffer& commandBuffer) const
    {
        vkCmdEndDebugUtilsLabelEXT(commandBuffer);
    }

    void GraphicsService::BeginQueueLabel(const VkQueue& queue, const std::string& labelName, const glm::vec4& labelColor) const
    {
        VkDebugUtilsLabelEXT label = {};
        label.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT;
        label.pNext = nullptr;
        label.pLabelName = labelName.c_str();
        std::memcpy(label.color, glm::value_ptr(labelColor), sizeof(glm::vec4));

        vkQueueBeginDebugUtilsLabelEXT(queue, &label);
    }

    void GraphicsService::InsertQueueLabel(const VkQueue& queue,
                                           const std::string& labelName,
                                           const glm::vec4& labelColor) const
    {
        VkDebugUtilsLabelEXT label = {};
        label.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT;
        label.pNext = nullptr;
        label.pLabelName = labelName.c_str();
        std::memcpy(label.color, glm::value_ptr(labelColor), sizeof(glm::vec4));

        vkQueueInsertDebugUtilsLabelEXT(queue, &label);
    }

    void GraphicsService::EndQueueLabel(const VkQueue& queue) const
    {
        vkQueueEndDebugUtilsLabelEXT(queue);
    }

#else  // GCE_BUILD_TYPE_RELEASE == 1

    void GraphicsService::SetDebugObjectName(VkObjectType, void*, const char*) const
    {
    }

    void GraphicsService::BeginCommandLabel(const VkCommandBuffer&, const std::string&, const glm::vec4&) const
    {
    }

    void GraphicsService::InsertCommandLabel(const VkCommandBuffer&, const std::string&, const glm::vec4&) const
    {
    }

    void GraphicsService::EndCommandLabel(const VkCommandBuffer&) const
    {
    }

    void GraphicsService::BeginQueueLabel(const VkQueue&, const std::string&, const glm::vec4&) const
    {
    }

    void GraphicsService::InsertQueueLabel(const VkQueue&, const std::string&, const glm::vec4&) const
    {
    }

    void GraphicsService::EndQueueLabel(const VkQueue&) const
    {
    }

#endif  // GCE_BUILD_TYPE_DEBUG

#pragma endregion

    void GraphicsService::InitializeVolk()
    {
        if (volkInitialize() != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not initialize volk.");
            GCE_THROW_EXCEPTION;
        }
    }

    void GraphicsService::CreateInstance()
    {
        VkApplicationInfo applicationInfo = {};
        applicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        applicationInfo.pApplicationName = "GCE Application";
        applicationInfo.applicationVersion = VK_MAKE_API_VERSION(0, 0, 0, 0);
        applicationInfo.pEngineName = "GCE";
        applicationInfo.engineVersion = VK_MAKE_API_VERSION(0, 0, 0, 0);
        applicationInfo.apiVersion = VK_API_VERSION_1_3;
        applicationInfo.pNext = nullptr;

        std::vector<const char*> requestedLayers = {};
        if (BuildType::IsDebug)
        {
            requestedLayers = GetRequiredValidationLayers();

            if (!CheckValidationLayerSupport(requestedLayers))
            {
                m_LoggerService.Error("Could not find requested instance layer.");
                GCE_THROW_EXCEPTION;
            }
        }

        std::vector<const char*> requiredInstanceExtensions = GetRequiredInstanceExtensions();
        if (!CheckInstanceExtensionSupport(requiredInstanceExtensions))
        {
            m_LoggerService.Error("Requested instance extensions are not supported.");
            GCE_THROW_EXCEPTION;
        }

        VkInstanceCreateInfo instanceCreateInfo = {};
        instanceCreateInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        instanceCreateInfo.pApplicationInfo = &applicationInfo;
        instanceCreateInfo.enabledExtensionCount = static_cast<uint32_t>(requiredInstanceExtensions.size());
        instanceCreateInfo.ppEnabledExtensionNames = requiredInstanceExtensions.data();
        instanceCreateInfo.enabledLayerCount = BuildType::IsDebug ? static_cast<uint32_t>(requestedLayers.size()) : 0u;
        instanceCreateInfo.ppEnabledLayerNames = BuildType::IsDebug ? requestedLayers.data() : nullptr;
        instanceCreateInfo.flags = 0u;
        instanceCreateInfo.pNext = nullptr;

        if (vkCreateInstance(&instanceCreateInfo, nullptr, &m_Instance) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create vulkan instance.");
            GCE_THROW_EXCEPTION;
        }

        volkLoadInstance(m_Instance);
    }

    void GraphicsService::DestroyInstance()
    {
        vkDestroyInstance(m_Instance, nullptr);
    }

    void GraphicsService::CreateDebugMessenger()
    {
        if (BuildType::IsRelease)
        {
            return;
        }

        VkDebugUtilsMessengerCreateInfoEXT debugUtilsMessengerCreateInfo = {};
        debugUtilsMessengerCreateInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        debugUtilsMessengerCreateInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT |
                                                        VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                                                        VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT;
        debugUtilsMessengerCreateInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                                                    VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                                                    VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
        debugUtilsMessengerCreateInfo.pfnUserCallback = DebugCallback;
        debugUtilsMessengerCreateInfo.pUserData = reinterpret_cast<void*>(&m_LoggerService);
        debugUtilsMessengerCreateInfo.pNext = nullptr;

        if (vkCreateDebugUtilsMessengerEXT(m_Instance, &debugUtilsMessengerCreateInfo, nullptr, &m_DebugMessenger) !=
            VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create debug messenger.");
            GCE_THROW_EXCEPTION;
        }
    }

    void GraphicsService::DestroyDebugMessenger()
    {
        if (BuildType::IsRelease)
        {
            return;
        }

        vkDestroyDebugUtilsMessengerEXT(m_Instance, m_DebugMessenger, nullptr);
    }

    void GraphicsService::CreateSurface()
    {
        if (!SDL_Vulkan_CreateSurface(m_WindowService.GetWindow(), m_Instance, nullptr, &m_Surface))
        {
            m_LoggerService.Error("Could not create surface.");
            GCE_THROW_EXCEPTION;
        }
    }

    void GraphicsService::DestroySurface()
    {
        SDL_Vulkan_DestroySurface(m_Instance, m_Surface, nullptr);
    }

    void GraphicsService::SelectPhysicalDevice()
    {
        uint32_t physicalDeviceCount = 0u;
        vkEnumeratePhysicalDevices(m_Instance, &physicalDeviceCount, nullptr);

        std::vector<VkPhysicalDevice> availablePhysicalDevices(physicalDeviceCount);
        vkEnumeratePhysicalDevices(m_Instance, &physicalDeviceCount, availablePhysicalDevices.data());

        std::multimap<uint32_t, VkPhysicalDevice> candicatePhysicalDevices;
        for (const auto& candicateDevice : availablePhysicalDevices)
        {
            if (IsDeviceSuitable(candicateDevice))
            {
                uint32_t rating = RatePhysicalDevice(candicateDevice);
                candicatePhysicalDevices.insert(std::make_pair(rating, candicateDevice));
            }
        }

        if (candicatePhysicalDevices.empty())
        {
            m_LoggerService.Error("Could not find any suitable physical device.");
            GCE_THROW_EXCEPTION;
        }

        m_PhysicalDevice = candicatePhysicalDevices.rbegin()->second;
    }

    void GraphicsService::CreateLogicalDevice()
    {
        std::vector<const char*> requiredDeviceExtensions = GetRequiredDeviceExtensions();

        VkPhysicalDeviceFeatures requestedDeviceFeatures = {};
        requestedDeviceFeatures.samplerAnisotropy = VK_TRUE;
        requestedDeviceFeatures.geometryShader = VK_TRUE;

        VkPhysicalDeviceDescriptorIndexingFeatures descriptorIndexingFeatures = {};
        descriptorIndexingFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES;
        descriptorIndexingFeatures.pNext = nullptr;
        descriptorIndexingFeatures.runtimeDescriptorArray = VK_TRUE;
        descriptorIndexingFeatures.descriptorBindingPartiallyBound = VK_TRUE;
        descriptorIndexingFeatures.shaderSampledImageArrayNonUniformIndexing = VK_TRUE;
        descriptorIndexingFeatures.descriptorBindingSampledImageUpdateAfterBind = VK_TRUE;
        descriptorIndexingFeatures.shaderUniformBufferArrayNonUniformIndexing = VK_TRUE;
        descriptorIndexingFeatures.descriptorBindingUniformBufferUpdateAfterBind = VK_TRUE;
        descriptorIndexingFeatures.shaderStorageBufferArrayNonUniformIndexing = VK_TRUE;
        descriptorIndexingFeatures.descriptorBindingStorageBufferUpdateAfterBind = VK_TRUE;

        VkPhysicalDeviceDynamicRenderingFeatures dynamicRenderingFeatures = {};
        dynamicRenderingFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES;
        dynamicRenderingFeatures.dynamicRendering = VK_TRUE;
        dynamicRenderingFeatures.pNext = &descriptorIndexingFeatures;

        m_GraphicsQueueIndex = GetQueueFamily(m_PhysicalDevice, VK_QUEUE_GRAPHICS_BIT);
        m_PresentationQueueIndex = GetPresentationQueueFamily(m_PhysicalDevice);

        std::vector<VkDeviceQueueCreateInfo> queueCreateInfos = {};
        std::set<uint32_t> uniqueQueueFamilies = {m_GraphicsQueueIndex, m_PresentationQueueIndex};

        float queuePriority = 1.0f;
        for (uint32_t queueFamily : uniqueQueueFamilies)
        {
            VkDeviceQueueCreateInfo queueCreateInfo = {};

            queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queueCreateInfo.queueFamilyIndex = queueFamily;
            queueCreateInfo.queueCount = 1;
            queueCreateInfo.pQueuePriorities = &queuePriority;
            queueCreateInfo.flags = 0u;
            queueCreateInfo.pNext = nullptr;

            queueCreateInfos.push_back(queueCreateInfo);
        }

        VkDeviceCreateInfo deviceCreateInfo = {};
        deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        deviceCreateInfo.enabledLayerCount = 0u;
        deviceCreateInfo.ppEnabledLayerNames = nullptr;
        deviceCreateInfo.enabledExtensionCount = static_cast<uint32_t>(requiredDeviceExtensions.size());
        deviceCreateInfo.ppEnabledExtensionNames = requiredDeviceExtensions.data();
        deviceCreateInfo.pEnabledFeatures = &requestedDeviceFeatures;
        deviceCreateInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());
        deviceCreateInfo.pQueueCreateInfos = queueCreateInfos.data();
        deviceCreateInfo.flags = 0u;
        deviceCreateInfo.pNext = &dynamicRenderingFeatures;

        if (vkCreateDevice(m_PhysicalDevice, &deviceCreateInfo, nullptr, &m_LogicalDevice) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create logical device.");
            GCE_THROW_EXCEPTION;
        }

        volkLoadDevice(m_LogicalDevice);

        vkGetDeviceQueue(m_LogicalDevice, m_GraphicsQueueIndex, 0u, &m_GraphicsQueue);
        vkGetDeviceQueue(m_LogicalDevice, m_PresentationQueueIndex, 0u, &m_PresentationQueue);
    }

    void GraphicsService::DestroyLogicalDevice()
    {
        vkDestroyDevice(m_LogicalDevice, nullptr);
    }

    void GraphicsService::GetDeviceFeaturesAndProperties()
    {
        vkGetPhysicalDeviceFeatures(m_PhysicalDevice, &m_DeviceFeatures);
        vkGetPhysicalDeviceProperties(m_PhysicalDevice, &m_DeviceProperties);

        m_LoggerService.Info("Selected {} for rendering.", m_DeviceProperties.deviceName);
    }

    void GraphicsService::SetServiceDebugObjectNames()
    {
        SetDebugObjectName(VK_OBJECT_TYPE_INSTANCE, m_Instance, "Service_Instance");

        // TODO: It does not work on Nvidia GPU. Handle this issue in future.
        // SetDebugObjectName(VK_OBJECT_TYPE_DEBUG_UTILS_MESSENGER_EXT, m_DebugMessenger, "Service_DebugMessenger");

        SetDebugObjectName(VK_OBJECT_TYPE_SURFACE_KHR, m_Surface, "Service_Surface");
        SetDebugObjectName(VK_OBJECT_TYPE_PHYSICAL_DEVICE, m_PhysicalDevice, "Service_PhysicalDevice");
        SetDebugObjectName(VK_OBJECT_TYPE_DEVICE, m_LogicalDevice, "Service_LogicalDevice");
        SetDebugObjectName(VK_OBJECT_TYPE_QUEUE, m_GraphicsQueue, "Service_GraphicsQueue");
        SetDebugObjectName(VK_OBJECT_TYPE_QUEUE, m_PresentationQueue, "Service_PresentationQueue");
    }

    void GraphicsService::CreateSwapchain()
    {
        SwapchainSupportDetails swapchainSupportDetails;
        GetSwapchainSupportDetails(m_PhysicalDevice, swapchainSupportDetails);

        m_SwapchainExtent = ChooseSwapchainExtent(swapchainSupportDetails.m_SurfaceCapabilities);
        m_SwapchainSurfaceFormat = ChooseSwapchainSurfaceFormat(swapchainSupportDetails.m_SurfaceFormats);
        VkPresentModeKHR presentMode = ChooseSwapchainPresentMode(swapchainSupportDetails.m_PresentModes);

        uint32_t swapchainImageCount = swapchainSupportDetails.m_SurfaceCapabilities.minImageCount + 1u;
        if (swapchainSupportDetails.m_SurfaceCapabilities.maxImageCount > 0 &&
            swapchainImageCount > swapchainSupportDetails.m_SurfaceCapabilities.maxImageCount)
        {
            swapchainImageCount = swapchainSupportDetails.m_SurfaceCapabilities.maxImageCount;
        }

        std::array<uint32_t, 2u> queueFamilyIndices = {m_GraphicsQueueIndex, m_PresentationQueueIndex};

        VkSwapchainCreateInfoKHR swapchainCreateInfo = {};
        swapchainCreateInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        swapchainCreateInfo.surface = m_Surface;
        swapchainCreateInfo.presentMode = presentMode;
        swapchainCreateInfo.imageExtent = m_SwapchainExtent;
        swapchainCreateInfo.minImageCount = swapchainImageCount;
        swapchainCreateInfo.imageArrayLayers = 1u;
        swapchainCreateInfo.imageFormat = m_SwapchainSurfaceFormat.format;
        swapchainCreateInfo.imageColorSpace = m_SwapchainSurfaceFormat.colorSpace;
        swapchainCreateInfo.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
        swapchainCreateInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        swapchainCreateInfo.clipped = true;
        swapchainCreateInfo.preTransform = swapchainSupportDetails.m_SurfaceCapabilities.currentTransform;
        if (m_GraphicsQueueIndex != m_PresentationQueueIndex)
        {
            swapchainCreateInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
            swapchainCreateInfo.queueFamilyIndexCount = 2u;
            swapchainCreateInfo.pQueueFamilyIndices = queueFamilyIndices.data();
        }
        else
        {
            swapchainCreateInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
            swapchainCreateInfo.queueFamilyIndexCount = 0u;
            swapchainCreateInfo.pQueueFamilyIndices = nullptr;
        }
        swapchainCreateInfo.oldSwapchain = nullptr;
        swapchainCreateInfo.flags = 0u;
        swapchainCreateInfo.pNext = nullptr;

        if (vkCreateSwapchainKHR(m_LogicalDevice, &swapchainCreateInfo, nullptr, &m_Swapchain) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create swapchain.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_SWAPCHAIN_KHR, m_Swapchain, "Service_Swapchain");
    }

    void GraphicsService::DestroySwapchain()
    {
        vkDestroySwapchainKHR(m_LogicalDevice, m_Swapchain, nullptr);
        m_SwapchainGpuImages.Clear();
    }

    void GraphicsService::CreateSwapchainImageViews()
    {
        uint32_t swapchainImageCount = 0u;
        vkGetSwapchainImagesKHR(m_LogicalDevice, m_Swapchain, &swapchainImageCount, nullptr);

        std::vector<VkImage> swapchainImages(swapchainImageCount);
        vkGetSwapchainImagesKHR(m_LogicalDevice, m_Swapchain, &swapchainImageCount, swapchainImages.data());

        m_SwapchainGpuImages.Resize(swapchainImageCount);
        for (uint32_t i = 0; i < swapchainImageCount; i++)
        {
            m_SwapchainGpuImages[i].m_Image = swapchainImages[i];
            std::string imageDebugName = "Service_SwapchainImage" + std::to_string(i);
            SetDebugObjectName(VK_OBJECT_TYPE_IMAGE, m_SwapchainGpuImages[i].m_Image, imageDebugName.c_str());

            std::string imageViewDebugName = "Service_SwapchainImageView " + std::to_string(i);
            m_SwapchainGpuImages[i].m_FullImageView =
                CreateImageView(m_SwapchainGpuImages[i].m_Image, m_SwapchainSurfaceFormat.format, 1u, VK_IMAGE_ASPECT_COLOR_BIT,
                                imageViewDebugName.c_str());

            m_SwapchainGpuImages[i].m_ImageSize = glm::uvec2(m_SwapchainExtent.width, m_SwapchainExtent.height);
        }
    }

    void GraphicsService::DestroySwapchainImageViews()
    {
        for (uint32_t i = 0; i < m_SwapchainGpuImages.Size(); i++)
        {
            DestroyImageView(m_SwapchainGpuImages[i].m_FullImageView);
        }
    }

    void GraphicsService::CreateCommandPool()
    {
        VkCommandPoolCreateInfo commandPoolCreateInfo = {};
        commandPoolCreateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        commandPoolCreateInfo.queueFamilyIndex = m_GraphicsQueueIndex;
        commandPoolCreateInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        commandPoolCreateInfo.pNext = nullptr;

        if (vkCreateCommandPool(m_LogicalDevice, &commandPoolCreateInfo, nullptr, &m_CommandPool) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create command pool.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_COMMAND_POOL, m_CommandPool, "Service_CommandPool");
    }

    void GraphicsService::DestroyCommandPool()
    {
        vkDestroyCommandPool(m_LogicalDevice, m_CommandPool, nullptr);
    }

    void GraphicsService::CreateMemoryAllocator()
    {
        VmaVulkanFunctions vulkanFunctions = {};
        vulkanFunctions.vkAllocateMemory = vkAllocateMemory;
        vulkanFunctions.vkBindBufferMemory = vkBindBufferMemory;
        vulkanFunctions.vkBindBufferMemory2KHR = vkBindBufferMemory2;
        vulkanFunctions.vkBindImageMemory = vkBindImageMemory;
        vulkanFunctions.vkBindImageMemory2KHR = vkBindImageMemory2;
        vulkanFunctions.vkCmdCopyBuffer = vkCmdCopyBuffer;
        vulkanFunctions.vkCreateBuffer = vkCreateBuffer;
        vulkanFunctions.vkCreateImage = vkCreateImage;
        vulkanFunctions.vkDestroyBuffer = vkDestroyBuffer;
        vulkanFunctions.vkDestroyImage = vkDestroyImage;
        vulkanFunctions.vkFlushMappedMemoryRanges = vkFlushMappedMemoryRanges;
        vulkanFunctions.vkFreeMemory = vkFreeMemory;
        vulkanFunctions.vkGetBufferMemoryRequirements = vkGetBufferMemoryRequirements;
        vulkanFunctions.vkGetBufferMemoryRequirements2KHR = vkGetBufferMemoryRequirements2;
        vulkanFunctions.vkGetDeviceBufferMemoryRequirements = vkGetDeviceBufferMemoryRequirements;
        vulkanFunctions.vkGetDeviceImageMemoryRequirements = vkGetDeviceImageMemoryRequirements;
        vulkanFunctions.vkGetDeviceProcAddr = vkGetDeviceProcAddr;
        vulkanFunctions.vkGetImageMemoryRequirements = vkGetImageMemoryRequirements;
        vulkanFunctions.vkGetImageMemoryRequirements2KHR = vkGetImageMemoryRequirements2;
        vulkanFunctions.vkGetInstanceProcAddr = vkGetInstanceProcAddr;
        vulkanFunctions.vkGetPhysicalDeviceMemoryProperties = vkGetPhysicalDeviceMemoryProperties;
        vulkanFunctions.vkGetPhysicalDeviceMemoryProperties2KHR = vkGetPhysicalDeviceMemoryProperties2;
        vulkanFunctions.vkGetPhysicalDeviceProperties = vkGetPhysicalDeviceProperties;
        vulkanFunctions.vkInvalidateMappedMemoryRanges = vkInvalidateMappedMemoryRanges;
        vulkanFunctions.vkMapMemory = vkMapMemory;
        vulkanFunctions.vkUnmapMemory = vkUnmapMemory;

        VmaAllocatorCreateInfo allocatorCreateInfo = {};
        allocatorCreateInfo.vulkanApiVersion = VK_API_VERSION_1_3;
        allocatorCreateInfo.instance = m_Instance;
        allocatorCreateInfo.device = m_LogicalDevice;
        allocatorCreateInfo.physicalDevice = m_PhysicalDevice;
        allocatorCreateInfo.pVulkanFunctions = &vulkanFunctions;

        if (vmaCreateAllocator(&allocatorCreateInfo, &m_Allocator) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create vulkan memory allocator.");
            GCE_THROW_EXCEPTION;
        }
    }

    void GraphicsService::DestroyMemoryAllocator()
    {
        vmaDestroyAllocator(m_Allocator);
    }

    void GraphicsService::CreateBindlessDescriptorPool()
    {
        std::array<VkDescriptorPoolSize, 3u> poolSizes = {};
        std::array<VkDescriptorType, 3u> descriptorTypes = {
            VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER};

        for (size_t i = 0; i < poolSizes.size(); i++)
        {
            poolSizes[i].type = descriptorTypes[i];
            poolSizes[i].descriptorCount = m_BindlessDescriptorCount;
        }

        VkDescriptorPoolCreateInfo descriptorPoolCreateInfo = {};
        descriptorPoolCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        descriptorPoolCreateInfo.pNext = nullptr;
        descriptorPoolCreateInfo.flags =
            VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT | VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
        descriptorPoolCreateInfo.maxSets = 1u;
        descriptorPoolCreateInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
        descriptorPoolCreateInfo.pPoolSizes = poolSizes.data();

        m_BindlessDescriptorPool = CreateDescriptorPool(descriptorPoolCreateInfo, "Service_BindlessDescriptorPool");
    }

    void GraphicsService::DestroyBindlessDescriptorPool()
    {
        DestroyDescriptorPool(m_BindlessDescriptorPool);
    }

    void GraphicsService::CreateBindlessDescriptorSetLayout()
    {
        std::array<VkDescriptorSetLayoutBinding, 3u> bindings = {};
        std::array<VkDescriptorBindingFlags, 3u> flags = {};
        std::array<VkDescriptorType, 3u> type = {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                                                 VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER};

        for (size_t i = 0; i < bindings.size(); i++)
        {
            bindings[i].binding = static_cast<uint32_t>(i);
            bindings[i].pImmutableSamplers = nullptr;
            bindings[i].stageFlags = VK_SHADER_STAGE_ALL;
            bindings[i].descriptorType = type[i];
            bindings[i].descriptorCount = m_BindlessDescriptorCount;

            flags[i] = VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT | VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT;
        }

        VkDescriptorSetLayoutBindingFlagsCreateInfo descriptorSetLayoutBindingFlags = {};
        descriptorSetLayoutBindingFlags.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO;
        descriptorSetLayoutBindingFlags.pNext = nullptr;
        descriptorSetLayoutBindingFlags.bindingCount = static_cast<uint32_t>(bindings.size());
        descriptorSetLayoutBindingFlags.pBindingFlags = flags.data();

        VkDescriptorSetLayoutCreateInfo descriptorSetLayoutCreateInfo = {};
        descriptorSetLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
        descriptorSetLayoutCreateInfo.pNext = &descriptorSetLayoutBindingFlags;
        descriptorSetLayoutCreateInfo.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT;
        descriptorSetLayoutCreateInfo.bindingCount = static_cast<uint32_t>(bindings.size());
        descriptorSetLayoutCreateInfo.pBindings = bindings.data();

        if (vkCreateDescriptorSetLayout(m_LogicalDevice, &descriptorSetLayoutCreateInfo, nullptr,
                                        &m_BindlessDescriptorSetLayout) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create bindless descriptor set layout.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT, m_BindlessDescriptorSetLayout,
                           "Service_BindlessDescriptorSetLayout");
    }

    void GraphicsService::DestroyBindlessDescriptorSetLayout()
    {
        vkDestroyDescriptorSetLayout(m_LogicalDevice, m_BindlessDescriptorSetLayout, nullptr);
    }

    void GraphicsService::AllocateBindlessDescriptorSet()
    {
        VkDescriptorSetAllocateInfo descriptorSetAllocateInfo = {};
        descriptorSetAllocateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        descriptorSetAllocateInfo.pNext = nullptr;
        descriptorSetAllocateInfo.descriptorPool = m_BindlessDescriptorPool;
        descriptorSetAllocateInfo.descriptorSetCount = 1u;
        descriptorSetAllocateInfo.pSetLayouts = &m_BindlessDescriptorSetLayout;

        if (vkAllocateDescriptorSets(m_LogicalDevice, &descriptorSetAllocateInfo, &m_BindlessDescriptorSet) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not create bindless descriptor set.");
            GCE_THROW_EXCEPTION;
        }

        SetDebugObjectName(VK_OBJECT_TYPE_DESCRIPTOR_SET, m_BindlessDescriptorSet, "Service_BindlessDescriptorSet");
    }

    void GraphicsService::FreeBindlessDescriptorSet()
    {
        vkFreeDescriptorSets(m_LogicalDevice, m_BindlessDescriptorPool, 1u, &m_BindlessDescriptorSet);
    }

    void GraphicsService::CreateCachedSamplers()
    {
        const float maxLodLevel = static_cast<float>(CalculateMipmapLevelCount(m_DeviceProperties.limits.maxImageDimension2D,
                                                                               m_DeviceProperties.limits.maxImageDimension2D));

        m_NearestClampSampler = CreateSampler(VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE, VK_FILTER_NEAREST, VK_FILTER_NEAREST, 0.f,
                                              maxLodLevel, "Service_NearestClampSampler");

        m_NearestRepeatSampler = CreateSampler(VK_SAMPLER_ADDRESS_MODE_REPEAT, VK_FILTER_NEAREST, VK_FILTER_NEAREST, 0.f,
                                               maxLodLevel, "Service_NearestRepeatSampler");

        m_LinearClampSampler = CreateSampler(VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE, VK_FILTER_LINEAR, VK_FILTER_LINEAR, 0.f,
                                             maxLodLevel, "Service_LinearClampSampler");

        m_LinearRepeatSampler = CreateSampler(VK_SAMPLER_ADDRESS_MODE_REPEAT, VK_FILTER_LINEAR, VK_FILTER_LINEAR, 0.f,
                                              maxLodLevel, "Service_LinearRepeatSampler");
    }

    void GraphicsService::DestroyCachedSamplers()
    {
        DestroySampler(m_LinearRepeatSampler);
        DestroySampler(m_LinearClampSampler);
        DestroySampler(m_NearestRepeatSampler);
        DestroySampler(m_NearestClampSampler);
    }

    void GraphicsService::ClearDeletionQueue()
    {
        m_DeletionQueue.DeleteImmediately();
    }

    std::vector<const char*> GraphicsService::GetRequiredValidationLayers() const
    {
        return {"VK_LAYER_KHRONOS_validation"};
    }

    bool GraphicsService::CheckValidationLayerSupport(const std::vector<const char*>& requestedLayers) const
    {
        uint32_t availableLayerCount = 0u;
        vkEnumerateInstanceLayerProperties(&availableLayerCount, nullptr);

        std::vector<VkLayerProperties> availableLayers(availableLayerCount);
        vkEnumerateInstanceLayerProperties(&availableLayerCount, availableLayers.data());

        for (const auto& requestedLayer : requestedLayers)
        {
            bool requestedLayerFound = false;
            for (auto& availableLayer : availableLayers)
            {
                if (std::strcmp(requestedLayer, availableLayer.layerName) == 0)
                {
                    requestedLayerFound = true;
                    break;
                }
            }

            if (!requestedLayerFound)
            {
                return false;
            }
        }

        return true;
    }

    std::vector<const char*> GraphicsService::GetRequiredInstanceExtensions() const
    {
        uint32_t sdlExtensionCount = 0u;
        const char* const* sdlExtensions = nullptr;
        sdlExtensions = SDL_Vulkan_GetInstanceExtensions(&sdlExtensionCount);

        std::vector<const char*> requiredInstanceExtensions(sdlExtensions, sdlExtensions + sdlExtensionCount);

        if (BuildType::IsDebug)
        {
            requiredInstanceExtensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        }

        return requiredInstanceExtensions;
    }

    bool GraphicsService::CheckInstanceExtensionSupport(const std::vector<const char*>& requestedInstanceExtensions) const
    {
        uint32_t availableInstanceExtensionCount = 0u;
        vkEnumerateInstanceExtensionProperties(nullptr, &availableInstanceExtensionCount, nullptr);

        std::vector<VkExtensionProperties> availableInstanceExtensions(availableInstanceExtensionCount);
        vkEnumerateInstanceExtensionProperties(nullptr, &availableInstanceExtensionCount, availableInstanceExtensions.data());

        for (const auto& requestedExtension : requestedInstanceExtensions)
        {
            bool requestedExtensionFound = false;
            for (auto& availableInstanceExtension : availableInstanceExtensions)
            {
                if (std::strcmp(requestedExtension, availableInstanceExtension.extensionName) == 0)
                {
                    requestedExtensionFound = true;
                    break;
                }
            }

            if (!requestedExtensionFound)
            {
                return false;
            }
        }

        return true;
    }

    std::vector<const char*> GraphicsService::GetRequiredDeviceExtensions() const
    {
        return {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
    }

    bool GraphicsService::CheckDeviceExtensionSupport(const VkPhysicalDevice& physicalDevice) const
    {
        std::vector<const char*> requiredDeviceExtensions = GetRequiredDeviceExtensions();

        uint32_t availableDeviceExtensionCount = 0u;
        vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &availableDeviceExtensionCount, nullptr);

        std::vector<VkExtensionProperties> availableDeviceExtensions(availableDeviceExtensionCount);
        vkEnumerateDeviceExtensionProperties(physicalDevice, nullptr, &availableDeviceExtensionCount,
                                             availableDeviceExtensions.data());

        std::set<std::string> requiredExtensions(requiredDeviceExtensions.begin(), requiredDeviceExtensions.end());
        for (const auto& extension : availableDeviceExtensions)
        {
            requiredExtensions.erase(extension.extensionName);
        }

        return requiredExtensions.empty();
    }

    bool GraphicsService::AreRequiredQueueFamiliesExist(const VkPhysicalDevice& physicalDevice) const
    {
        bool isGraphicsQueueExist = false;
        bool isPresentationQueueExist = false;

        uint32_t queueFamilyCount = 0u;
        vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &queueFamilyCount, nullptr);

        VkQueueFamilyProperties2 sampleQueueFamilyProperty = {};
        sampleQueueFamilyProperty.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;
        sampleQueueFamilyProperty.pNext = nullptr;

        std::vector<VkQueueFamilyProperties2> availableQueueFamilies(queueFamilyCount, sampleQueueFamilyProperty);
        vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &queueFamilyCount, availableQueueFamilies.data());

        for (uint32_t i = 0; i < static_cast<uint32_t>(availableQueueFamilies.size()); i++)
        {
            const auto& queueFamily = availableQueueFamilies[i];

            if (queueFamily.queueFamilyProperties.queueFlags & VK_QUEUE_GRAPHICS_BIT)
            {
                isGraphicsQueueExist = true;
            }

            VkBool32 presentationSupport = 0u;
            vkGetPhysicalDeviceSurfaceSupportKHR(physicalDevice, i, m_Surface, &presentationSupport);
            if (presentationSupport)
            {
                isPresentationQueueExist = true;
            }

            if (isGraphicsQueueExist && isPresentationQueueExist)
            {
                return true;
            }
        }

        return false;
    }

    bool GraphicsService::IsDeviceSuitable(const VkPhysicalDevice& physicalDevice) const
    {
        VkPhysicalDeviceProperties2 deviceProperties = {};
        deviceProperties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
        deviceProperties.pNext = nullptr;

        vkGetPhysicalDeviceProperties2(physicalDevice, &deviceProperties);

        VkPhysicalDeviceDescriptorIndexingFeatures descriptorIndexingFeatures = {};
        descriptorIndexingFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES;
        descriptorIndexingFeatures.pNext = nullptr;

        VkPhysicalDeviceDynamicRenderingFeatures dynamicRenderingFeatures = {};
        dynamicRenderingFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES;
        dynamicRenderingFeatures.dynamicRendering = VK_TRUE;
        dynamicRenderingFeatures.pNext = &descriptorIndexingFeatures;

        VkPhysicalDeviceFeatures2 deviceFeatures = {};
        deviceFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
        deviceFeatures.pNext = &dynamicRenderingFeatures;

        vkGetPhysicalDeviceFeatures2(physicalDevice, &deviceFeatures);

        const uint32_t requestedMajorVersion = 1u;
        const uint32_t requestedMinorVersion = 3u;
        uint32_t major = VK_API_VERSION_MAJOR(deviceProperties.properties.apiVersion);
        uint32_t minor = VK_API_VERSION_MINOR(deviceProperties.properties.apiVersion);
        if (major < requestedMajorVersion || (major == requestedMajorVersion && minor < requestedMinorVersion))
        {
            return false;
        }

        if (!CheckDeviceExtensionSupport(physicalDevice))
        {
            return false;
        }

        if (!AreRequiredQueueFamiliesExist(physicalDevice))
        {
            return false;
        }

        if (!deviceFeatures.features.samplerAnisotropy && !deviceFeatures.features.geometryShader)
        {
            return false;
        }

        SwapchainSupportDetails swapchainSupportDetails;
        GetSwapchainSupportDetails(physicalDevice, swapchainSupportDetails);
        if (swapchainSupportDetails.m_PresentModes.empty() || swapchainSupportDetails.m_SurfaceFormats.empty())
        {
            return false;
        }

        if (!dynamicRenderingFeatures.dynamicRendering)
        {
            return false;
        }

        if (!descriptorIndexingFeatures.runtimeDescriptorArray || !descriptorIndexingFeatures.descriptorBindingPartiallyBound ||
            !descriptorIndexingFeatures.shaderSampledImageArrayNonUniformIndexing ||
            !descriptorIndexingFeatures.descriptorBindingSampledImageUpdateAfterBind ||
            !descriptorIndexingFeatures.shaderUniformBufferArrayNonUniformIndexing ||
            !descriptorIndexingFeatures.descriptorBindingUniformBufferUpdateAfterBind ||
            !descriptorIndexingFeatures.shaderStorageBufferArrayNonUniformIndexing ||
            !descriptorIndexingFeatures.descriptorBindingStorageBufferUpdateAfterBind)
        {
            return false;
        }

        return true;
    }

    uint32_t GraphicsService::RatePhysicalDevice(const VkPhysicalDevice& physicalDevice) const
    {
        uint32_t score = 0u;

        VkPhysicalDeviceProperties2 deviceProperties = {};
        deviceProperties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
        deviceProperties.pNext = nullptr;

        vkGetPhysicalDeviceProperties2(physicalDevice, &deviceProperties);

        if (deviceProperties.properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
        {
            score += 1000;
        }

        score += deviceProperties.properties.limits.maxImageDimension2D;

        return score;
    }

    uint32_t GraphicsService::GetQueueFamily(const VkPhysicalDevice& physicalDevice, VkQueueFlagBits requestedQueueFamily) const
    {
        uint32_t queueFamilyCount = 0u;
        vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &queueFamilyCount, nullptr);

        VkQueueFamilyProperties2 sampleQueueFamilyProperty = {};
        sampleQueueFamilyProperty.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;
        sampleQueueFamilyProperty.pNext = nullptr;

        std::vector<VkQueueFamilyProperties2> availableQueueFamilies(queueFamilyCount, sampleQueueFamilyProperty);
        vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &queueFamilyCount, availableQueueFamilies.data());

        for (uint32_t i = 0; i < static_cast<uint32_t>(availableQueueFamilies.size()); i++)
        {
            if (availableQueueFamilies[i].queueFamilyProperties.queueFlags & static_cast<VkQueueFlags>(requestedQueueFamily))
            {
                return i;
            }
        }

        return 0u;
    }

    uint32_t GraphicsService::GetPresentationQueueFamily(const VkPhysicalDevice& physicalDevice) const
    {
        uint32_t queueFamilyCount = 0u;
        vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &queueFamilyCount, nullptr);

        VkQueueFamilyProperties2 sampleQueueFamilyProperty = {};
        sampleQueueFamilyProperty.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;
        sampleQueueFamilyProperty.pNext = nullptr;

        std::vector<VkQueueFamilyProperties2> availableQueueFamilies(queueFamilyCount, sampleQueueFamilyProperty);
        vkGetPhysicalDeviceQueueFamilyProperties2(physicalDevice, &queueFamilyCount, availableQueueFamilies.data());

        for (uint32_t i = 0; i < static_cast<uint32_t>(availableQueueFamilies.size()); i++)
        {
            VkBool32 presentationSupport = 0u;
            vkGetPhysicalDeviceSurfaceSupportKHR(physicalDevice, i, m_Surface, &presentationSupport);
            if (presentationSupport)
            {
                return i;
            }
        }

        return 0u;
    }

    void GraphicsService::GetSwapchainSupportDetails(const VkPhysicalDevice& physicalDevice,
                                                     SwapchainSupportDetails& support) const
    {
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, m_Surface, &support.m_SurfaceCapabilities);

        uint32_t availableSurfaceFormatCount = 0u;
        vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, m_Surface, &availableSurfaceFormatCount, nullptr);
        if (availableSurfaceFormatCount != 0u)
        {
            support.m_SurfaceFormats.resize(availableSurfaceFormatCount);
            vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice, m_Surface, &availableSurfaceFormatCount,
                                                 support.m_SurfaceFormats.data());
        }

        uint32_t availablePresentModeCount = 0u;
        vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, m_Surface, &availablePresentModeCount, nullptr);
        if (availablePresentModeCount != 0u)
        {
            support.m_PresentModes.resize(availablePresentModeCount);
            vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice, m_Surface, &availablePresentModeCount,
                                                      support.m_PresentModes.data());
        }
    }

    VkSurfaceFormatKHR GraphicsService::ChooseSwapchainSurfaceFormat(
        const std::vector<VkSurfaceFormatKHR>& availableSurfaceFormats) const
    {
        for (const auto& availableFormat : availableSurfaceFormats)
        {
            if (availableFormat.format == VK_FORMAT_B8G8R8A8_UNORM &&
                availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            {
                return availableFormat;
            }
        }

        for (const auto& availableFormat : availableSurfaceFormats)
        {
            if (availableFormat.format == VK_FORMAT_R8G8B8A8_UNORM &&
                availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            {
                return availableFormat;
            }
        }

        return availableSurfaceFormats.front();
    }

    VkPresentModeKHR GraphicsService::ChooseSwapchainPresentMode(
        const std::vector<VkPresentModeKHR>& availablePresentModes) const
    {
        for (const auto& availablePresentMode : availablePresentModes)
        {
            if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR)
            {
                return availablePresentMode;
            }
        }

        for (const auto& availablePresentMode : availablePresentModes)
        {
            if (availablePresentMode == VK_PRESENT_MODE_IMMEDIATE_KHR)
            {
                return availablePresentMode;
            }
        }

        return VK_PRESENT_MODE_FIFO_KHR;
    }

    VkExtent2D GraphicsService::ChooseSwapchainExtent(const VkSurfaceCapabilitiesKHR& capabilities) const
    {
        if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
        {
            return capabilities.currentExtent;
        }

        glm::ivec2 framebufferSize = m_WindowService.GetFramebufferSize();

        VkExtent2D actualExtent = {static_cast<uint32_t>(framebufferSize.x), static_cast<uint32_t>(framebufferSize.y)};

        actualExtent.width =
            std::clamp(actualExtent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
        actualExtent.height =
            std::clamp(actualExtent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

        return actualExtent;
    }

    VKAPI_ATTR VkBool32 VKAPI_CALL GraphicsService::DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
                                                                  VkDebugUtilsMessageTypeFlagsEXT,
                                                                  const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
                                                                  void* pUserData)
    {
        LoggerService* loggerService = reinterpret_cast<LoggerService*>(pUserData);

        if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
        {
            loggerService->Error("{}", pCallbackData->pMessage);
        }
        else if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
        {
            loggerService->Warning("{}", pCallbackData->pMessage);
        }
        else if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT)
        {
            loggerService->Info("{}", pCallbackData->pMessage);
        }

        return VK_FALSE;
    }

    VkCommandBuffer GraphicsService::BeginOneTimeCommandBuffer() const
    {
        VkCommandBuffer commandBuffer = AllocateCommandBuffer("Service_OneTimeCommands");

        VkCommandBufferBeginInfo commandBufferBeginInfo = {};
        commandBufferBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        commandBufferBeginInfo.pNext = nullptr;
        commandBufferBeginInfo.flags = 0u;
        commandBufferBeginInfo.pInheritanceInfo = nullptr;

        vkBeginCommandBuffer(commandBuffer, &commandBufferBeginInfo);

        return commandBuffer;
    }

    void GraphicsService::EndOneTimeCommandBuffer(VkCommandBuffer& commandBuffer) const
    {
        vkEndCommandBuffer(commandBuffer);

        VkFence isCommandBufferDone = CreateFence(false, "Service_IsOneTimeSubmitDoneFence");

        VkSubmitInfo submitInfo = {};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.pNext = nullptr;
        submitInfo.commandBufferCount = 1u;
        submitInfo.pCommandBuffers = &commandBuffer;
        submitInfo.waitSemaphoreCount = 0u;
        submitInfo.pWaitSemaphores = nullptr;
        submitInfo.signalSemaphoreCount = 0u;
        submitInfo.pSignalSemaphores = nullptr;

        if (vkQueueSubmit(m_GraphicsQueue, 1u, &submitInfo, isCommandBufferDone) != VK_SUCCESS)
        {
            m_LoggerService.Error("Could not submit one time command buffer to queue.");
            GCE_THROW_EXCEPTION;
        }

        vkWaitForFences(m_LogicalDevice, 1u, &isCommandBufferDone, VK_TRUE, std::numeric_limits<uint64_t>::max());
        DestroyFence(isCommandBufferDone);
        FreeCommandBuffer(commandBuffer);
    }

    VkFormat GraphicsService::GetSampledImageFormat(PixelFormat pixelFormat) const
    {
        switch (pixelFormat)
        {
            case PixelFormat::R8_Unorm:
                return VK_FORMAT_R8_UNORM;
            case PixelFormat::R8_Snorm:
                return VK_FORMAT_R8_SNORM;
            case PixelFormat::R8_Uint:
                return VK_FORMAT_R8_UINT;
            case PixelFormat::R8_Sint:
                return VK_FORMAT_R8_SINT;
            case PixelFormat::R8_Srgb:
                return VK_FORMAT_R8_SRGB;
            case PixelFormat::R16_Unorm:
                return VK_FORMAT_R16_UNORM;
            case PixelFormat::R16_Snorm:
                return VK_FORMAT_R16_SNORM;
            case PixelFormat::R16_Uint:
                return VK_FORMAT_R16_UINT;
            case PixelFormat::R16_Sint:
                return VK_FORMAT_R16_SINT;
            case PixelFormat::R16_Float:
                return VK_FORMAT_R16_SFLOAT;
            case PixelFormat::R32_Uint:
                return VK_FORMAT_R32_UINT;
            case PixelFormat::R32_Sint:
                return VK_FORMAT_R32_SINT;
            case PixelFormat::R32_Float:
                return VK_FORMAT_R32_SFLOAT;

            case PixelFormat::Rg8_Unorm:
                return VK_FORMAT_R8G8_UNORM;
            case PixelFormat::Rg8_Snorm:
                return VK_FORMAT_R8G8_SNORM;
            case PixelFormat::Rg8_Uint:
                return VK_FORMAT_R8G8_UINT;
            case PixelFormat::Rg8_Sint:
                return VK_FORMAT_R8G8_SINT;
            case PixelFormat::Rg8_Srgb:
                return VK_FORMAT_R8G8_SRGB;
            case PixelFormat::Rg16_Unorm:
                return VK_FORMAT_R16G16_UNORM;
            case PixelFormat::Rg16_Snorm:
                return VK_FORMAT_R16G16_SNORM;
            case PixelFormat::Rg16_Uint:
                return VK_FORMAT_R16G16_UINT;
            case PixelFormat::Rg16_Sint:
                return VK_FORMAT_R16G16_SINT;
            case PixelFormat::Rg16_Float:
                return VK_FORMAT_R16G16_SFLOAT;
            case PixelFormat::Rg32_Uint:
                return VK_FORMAT_R32G32_UINT;
            case PixelFormat::Rg32_Sint:
                return VK_FORMAT_R32G32_SINT;
            case PixelFormat::Rg32_Float:
                return VK_FORMAT_R32G32_SFLOAT;

            case PixelFormat::Rgba8_Unorm:
                return VK_FORMAT_R8G8B8A8_UNORM;
            case PixelFormat::Rgba8_Snorm:
                return VK_FORMAT_R8G8B8A8_SNORM;
            case PixelFormat::Rgba8_Uint:
                return VK_FORMAT_R8G8B8A8_UINT;
            case PixelFormat::Rgba8_Sint:
                return VK_FORMAT_R8G8B8A8_SINT;
            case PixelFormat::Rgba8_Srgb:
                return VK_FORMAT_R8G8B8A8_SRGB;
            case PixelFormat::Rgba16_Unorm:
                return VK_FORMAT_R16G16B16A16_UNORM;
            case PixelFormat::Rgba16_Snorm:
                return VK_FORMAT_R16G16B16A16_SNORM;
            case PixelFormat::Rgba16_Uint:
                return VK_FORMAT_R16G16B16A16_UINT;
            case PixelFormat::Rgba16_Sint:
                return VK_FORMAT_R16G16B16A16_SINT;
            case PixelFormat::Rgba16_Float:
                return VK_FORMAT_R16G16B16A16_SFLOAT;
            case PixelFormat::Rgba32_Uint:
                return VK_FORMAT_R32G32B32A32_UINT;
            case PixelFormat::Rgba32_Sint:
                return VK_FORMAT_R32G32B32A32_SINT;
            case PixelFormat::Rgba32_Float:
                return VK_FORMAT_R32G32B32A32_SFLOAT;

            case PixelFormat::Unknown:
            default:
                m_LoggerService.Warning("Unsupported PixelFormat detected while determining sampled image format.");
                return VK_FORMAT_UNDEFINED;
        }
    }

    void GraphicsService::RemoveFromBindlessDescriptorSet(GpuBuffer& gpuBuffer)
    {
        if (gpuBuffer.m_Handle == BindlessHandle::Invalid)
        {
            return;
        }

        const uint32_t index = static_cast<uint32_t>(gpuBuffer.m_Handle);

        switch (gpuBuffer.m_BindlessType)
        {
            case BindlessBufferType::Storage:
                m_StorageBufferIndexManager.FreeIndex(index);
                break;
            case BindlessBufferType::Uniform:
                m_UniformBufferIndexManager.FreeIndex(index);
                break;
            case BindlessBufferType::None:
                m_LoggerService.Error("Gpu buffer has a bindless handle but no bindless buffer type.");
                GCE_THROW_EXCEPTION;
        }

        gpuBuffer.m_Handle = BindlessHandle::Invalid;
        gpuBuffer.m_BindlessType = BindlessBufferType::None;
    }

    void GraphicsService::RemoveFromBindlessDescriptorSet(GpuImage& gpuImage)
    {
        if (gpuImage.m_Handle != BindlessHandle::Invalid)
        {
            m_ImageIndexManager.FreeIndex(static_cast<uint32_t>(gpuImage.m_Handle));
            gpuImage.m_Handle = BindlessHandle::Invalid;
        }
    }

    void GraphicsService::DestroyGpuImage(GpuImage& gpuImage) const
    {
        if (gpuImage.m_Handle != BindlessHandle::Invalid)
        {
            m_LoggerService.Warning(
                "Gpu image destroyed without unbinding from bindless descriptor set. This may exhaust descriptor indices. "
                "Ensure manual removal when using non-queued deletion methods.");
        }

        DestroyImageView(gpuImage.m_FullImageView);

        vmaDestroyImage(m_Allocator, gpuImage.m_Image, gpuImage.m_Allocation);
        gpuImage.m_Image = VK_NULL_HANDLE;
        gpuImage.m_Allocation = VK_NULL_HANDLE;
    }

    void GraphicsService::DestroyGpuBuffer(GpuBuffer& gpuBuffer) const
    {
        if (gpuBuffer.m_Handle != BindlessHandle::Invalid)
        {
            m_LoggerService.Warning(
                "Gpu buffer destroyed without unbinding from bindless descriptor set. This may exhaust descriptor indices. "
                "Ensure manual removal when using non-queued deletion methods.");
        }

        vmaDestroyBuffer(m_Allocator, gpuBuffer.m_Buffer, gpuBuffer.m_Allocation);
        gpuBuffer.m_Buffer = VK_NULL_HANDLE;
        gpuBuffer.m_Allocation = VK_NULL_HANDLE;
        gpuBuffer.m_AllocationInfo = {};
    }

    uint32_t GraphicsService::CalculateMipmapLevelCount(uint32_t width, uint32_t height) const
    {
        float maxDimension = static_cast<float>(glm::max(width, height));
        return static_cast<uint32_t>(glm::floor(glm::log2(maxDimension))) + 1u;
    }

    void GraphicsService::GenerateMipmap(const VkCommandBuffer& commandBuffer,
                                         const GpuImage& gpuImage,
                                         uint32_t mipLevels) const
    {
        int32_t mipWidth = static_cast<int32_t>(gpuImage.m_ImageSize.x);
        int32_t mipHeight = static_cast<int32_t>(gpuImage.m_ImageSize.y);

        for (uint32_t i = 0; i < mipLevels - 1u; i++)
        {
            uint32_t sourceLevel = i;
            uint32_t destinationLevel = i + 1u;

            InsertImageMemoryBarrier(commandBuffer, gpuImage.m_Image, VK_IMAGE_ASPECT_COLOR_BIT, sourceLevel, 1u,
                                     VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                                     VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                     VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT);

            InsertImageMemoryBarrier(commandBuffer, gpuImage.m_Image, VK_IMAGE_ASPECT_COLOR_BIT, destinationLevel, 1u,
                                     VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                                     VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0u,
                                     VK_ACCESS_TRANSFER_WRITE_BIT);

            VkImageBlit imageBlit = {};

            imageBlit.srcOffsets[0] = {0, 0, 0};
            imageBlit.srcOffsets[1] = {mipWidth, mipHeight, 1};
            imageBlit.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            imageBlit.srcSubresource.baseArrayLayer = 0u;
            imageBlit.srcSubresource.layerCount = 1u;
            imageBlit.srcSubresource.mipLevel = sourceLevel;

            imageBlit.dstOffsets[0] = {0, 0, 0};
            imageBlit.dstOffsets[1] = {mipWidth > 1 ? mipWidth / 2 : 1, mipHeight > 1 ? mipHeight / 2 : 1, 1};
            imageBlit.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            imageBlit.dstSubresource.baseArrayLayer = 0u;
            imageBlit.dstSubresource.layerCount = 1u;
            imageBlit.dstSubresource.mipLevel = destinationLevel;

            vkCmdBlitImage(commandBuffer, gpuImage.m_Image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, gpuImage.m_Image,
                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1u, &imageBlit, VK_FILTER_LINEAR);

            mipWidth = glm::max(mipWidth / 2, 1);
            mipHeight = glm::max(mipHeight / 2, 1);
        }

        InsertImageMemoryBarrier(commandBuffer, gpuImage.m_Image, VK_IMAGE_ASPECT_COLOR_BIT, mipLevels - 1u, 1u,
                                 VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                 VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT);
    }

}  // namespace gce