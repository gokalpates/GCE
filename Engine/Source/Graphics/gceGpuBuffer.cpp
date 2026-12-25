#include "Graphics/gceGpuBuffer.h"

namespace gce
{
    GpuBuffer::GpuBuffer()
        : m_Buffer(VK_NULL_HANDLE),
          m_Allocation(VK_NULL_HANDLE),
          m_AllocationInfo({}),
          m_Handle(BindlessHandle::Invalid),
          m_BindlessType(BindlessBufferType::None)
    {
    }
}  // namespace gce