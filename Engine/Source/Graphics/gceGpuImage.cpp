#include "Graphics/gceGpuImage.h"

namespace gce
{
    GpuImage::GpuImage()
        : m_Image(VK_NULL_HANDLE),
          m_FullImageView(VK_NULL_HANDLE),
          m_Allocation(VK_NULL_HANDLE),
          m_Handle(BindlessHandle::Invalid),
          m_ImageSize(glm::uvec2(0u))
    {
    }
}  // namespace gce
