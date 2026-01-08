#pragma once

#include <cstdint>
#include <filesystem>

#include <glm/glm.hpp>

#include "Core/gceCpuBufferView.h"
#include "Core/gcePixelFormat.h"

namespace gce
{
    class CpuImage
    {
        public:
            CpuImage();
            ~CpuImage();

            CpuImage(const CpuImage& other);
            CpuImage& operator=(const CpuImage& other);
            CpuImage(CpuImage&& other) noexcept;
            CpuImage& operator=(CpuImage&& other) noexcept;

            bool Create(glm::ivec2 size, PixelFormat pixelFormat);
            bool SetData(const CpuBufferView& buffer);
            bool SetData(const void* data, uint64_t size);
            bool LoadFromDisk(const std::filesystem::path& path, bool sRGB, bool flipVertically);
            bool Empty() const;
            void Clear();

            glm::ivec2 GetSize() const;
            PixelFormat GetPixelFormat() const;
            uint64_t GetTotalSizeInBytes() const;
            CpuBufferView GetCpuBufferView() const;
            bool ReinterpretPixelFormat(PixelFormat pixelFormat);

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

            glm::ivec2 m_Size;
            PixelFormat m_PixelFormat;
            void* m_Pixels;
    };
}  // namespace gce
