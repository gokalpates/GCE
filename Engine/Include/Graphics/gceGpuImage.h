#pragma once

#include <volk.h>
#include <glm/vec2.hpp>
#include <vk_mem_alloc.h>

#include "Graphics/gceBindlessHandle.h"

namespace gce
{
    class GpuImage
    {
        public:
            GpuImage();

            VkImage m_Image;
            VkImageView m_FullImageView;
            VmaAllocation m_Allocation;
            BindlessHandle m_Handle;
            glm::uvec2 m_ImageSize;
    };
}  // namespace gce