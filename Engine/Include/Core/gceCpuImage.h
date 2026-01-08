#pragma once

#include <cstdint>
#include <filesystem>

#include "Core/gceCpuBufferView.h"
#include "Core/gcePixelFormat.h"

namespace gce
{
    class CpuImage
    {
        public:
            CpuImage();
            CpuImage(int width, int height, PixelFormat pixelFormat);
            ~CpuImage();

            CpuImage(const CpuImage& other);
            CpuImage& operator=(const CpuImage& other);
            CpuImage(CpuImage&& other) noexcept;
            CpuImage& operator=(CpuImage&& other) noexcept;

            bool LoadFromDisk(const std::filesystem::path& path, bool sRGB, bool flipVertically);
            bool Empty() const;
            void Clear();

            int GetWidth() const;
            int GetHeight() const;
            PixelFormat GetPixelFormat() const;
            bool ReinterpretPixelFormat(PixelFormat pixelFormat);
            uint64_t GetTotalSizeInBytes() const;

            CpuBufferView GetCpuBufferView() const;

            template <typename T>
            T* GetPixelsAs()
            {
                return reinterpret_cast<T*>(m_Pixels);
            }

        private:
            bool Load8Bit(const std::filesystem::path& path, bool sRGB, bool flipVertically);
            bool Load16Bit(const std::filesystem::path& path, bool flipVertically);
            bool Load32Bit(const std::filesystem::path& path, bool flipVertically);
            void DeterminePixelFormat(int numberOfChannels, int bitDepth, bool sRGB);

            int m_Width;
            int m_Height;
            PixelFormat m_PixelFormat;
            void* m_Pixels;
    };
}  // namespace gce
