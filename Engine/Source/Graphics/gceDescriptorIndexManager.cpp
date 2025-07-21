#include "Graphics/gceDescriptorIndexManager.h"

namespace gce
{
    DescriptorIndexManager::DescriptorIndexManager(const uint32_t indexSize) : m_IndexSize(indexSize), m_NextIndex(0u)
    {
    }

    bool DescriptorIndexManager::IsIndexAvailable() const
    {
        return !m_AvailableIndices.empty() || m_NextIndex < m_IndexSize;
    }

    std::optional<uint32_t> DescriptorIndexManager::AllocateIndex()
    {
        if (!IsIndexAvailable())
        {
            return std::nullopt;
        }

        if (!m_AvailableIndices.empty())
        {
            uint32_t index = m_AvailableIndices.front();
            m_AvailableIndices.pop();

            return index;
        }

        return m_NextIndex++;
    }

    void DescriptorIndexManager::FreeIndex(uint32_t index)
    {
        m_AvailableIndices.push(index);
    }
}  // namespace gce