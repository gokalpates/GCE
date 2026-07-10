#pragma once

#include <queue>
#include <optional>
#include <cstdint>

namespace gce
{
    class DescriptorIndexManager
    {
        public:
            DescriptorIndexManager(const uint32_t indexSize);

            bool IsIndexAvailable() const;
            std::optional<uint32_t> AllocateIndex();
            void FreeIndex(uint32_t index);

        private:
            const uint32_t m_IndexSize;
            uint32_t m_NextIndex;

            std::queue<uint32_t> m_AvailableIndices;
    };
}  // namespace gce
