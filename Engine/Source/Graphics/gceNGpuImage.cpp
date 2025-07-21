#include "Graphics/gceNGpuImage.h"

namespace gce
{
    NGpuImage::NGpuImage(uint32_t size)
    {
        Resize(size);
    }

    void NGpuImage::Resize(uint32_t size)
    {
        m_NImages.resize(size);
    }

    uint32_t NGpuImage::Size() const
    {
        return static_cast<uint32_t>(m_NImages.size());
    }

    void NGpuImage::Clear()
    {
        m_NImages.clear();
    }

    GpuImage& NGpuImage::operator[](uint32_t index)
    {
        return m_NImages[index];
    }

    const GpuImage& NGpuImage::operator[](uint32_t index) const
    {
        return m_NImages[index];
    }
}  // namespace gce