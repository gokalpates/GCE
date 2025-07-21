#pragma once

#include <volk.h>
#include <vma.h>

#include "Graphics/gceBindlessHandle.h"

namespace gce
{
    class GpuBuffer
    {
        public:
            GpuBuffer();

            VkBuffer m_Buffer;
            VmaAllocation m_Allocation;
            VmaAllocationInfo m_AllocationInfo;
            BindlessHandle m_Handle;
    };
}  // namespace gce