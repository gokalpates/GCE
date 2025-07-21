#pragma once

#include <cstdint>
#include <filesystem>

#include "Core/gceCpuBufferView.h"

namespace gce
{
    class CpuImage
    {
        public:
            CpuImage();
            CpuImage(int width, int height, int numberOfChannels, int channelSizeInBytes);
            ~CpuImage();

            CpuImage(const CpuImage& other);
            CpuImage& operator=(const CpuImage& other);
            CpuImage(CpuImage&& other) noexcept;
            CpuImage& operator=(CpuImage&& other) noexcept;

            bool LoadFromDisk(const std::filesystem::path& fullPath, bool flipVertically = false, int forcedChannelCount = 0);
            bool Empty() const;
            void Clear();

            int GetWidth() const;
            int GetHeight() const;
            int GetNumberOfChannels() const;
            int GetChannelSizeInBytes() const;
            uint64_t GetTotalSizeInBytes() const;

            CpuBufferView GetCpuBufferView() const;

            template<typename T>
            T* GetPixelsAs()
            {
                return reinterpret_cast<T*>(m_Pixels);
            }

        private:
            bool Load8Bit(const std::filesystem::path& fullPath, bool flipVertically, int forcedChannelCount);
            bool Load16Bit(const std::filesystem::path& fullPath, bool flipVertically, int forcedChannelCount);
            bool Load32Bit(const std::filesystem::path& fullPath, bool flipVertically, int forcedChannelCount);

            int m_Width;
            int m_Height;
            int m_NumberOfChannels;
            int m_ChannelSizeInBytes;
            void* m_Pixels;
    };
}  // namespace gce
