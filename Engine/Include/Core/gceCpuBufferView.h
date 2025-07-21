#pragma once

#include <cstdint>
#include <vector>

namespace gce
{
    class CpuBufferView
    {
        public:
            CpuBufferView() : m_Data(nullptr), m_SizeInBytes(0u)
            {
            }

            CpuBufferView(const void* data, uint64_t sizeInBytes) : m_Data(data), m_SizeInBytes(sizeInBytes)
            {
            }

            CpuBufferView(const CpuBufferView& other) : m_Data(other.m_Data), m_SizeInBytes(other.m_SizeInBytes)
            {
            }

            template <typename T>
            CpuBufferView(const std::vector<T>& container)
                : m_Data(container.data()), m_SizeInBytes(static_cast<uint64_t>(sizeof(T) * container.size()))
            {
            }

            const void* const GetData() const
            {
                return m_Data;
            }

            uint64_t GetSizeInBytes() const
            {
                return m_SizeInBytes;
            }

        private:
            const void* m_Data;
            uint64_t m_SizeInBytes;
    };
}  // namespace gce