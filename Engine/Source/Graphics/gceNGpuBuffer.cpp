#include "Graphics/gceNGpuBuffer.h"

namespace gce
{
    NGpuBuffer::NGpuBuffer(uint32_t size)
    {
        Resize(size);
    }

    void NGpuBuffer::Resize(uint32_t size)
    {
        m_NBuffers.resize(size);
    }

    uint32_t NGpuBuffer::Size() const
    {
        return static_cast<uint32_t>(m_NBuffers.size());
    }

    void NGpuBuffer::Clear()
    {
        m_NBuffers.clear();
    }

    GpuBuffer& NGpuBuffer::operator[](uint32_t index)
    {
        return m_NBuffers[index];
    }

    const GpuBuffer& NGpuBuffer::operator[](uint32_t index) const
    {
        return m_NBuffers[index];
    }
}  // namespace gce