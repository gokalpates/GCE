#include "Core/gceCpuImage.h"

#include <stb_image.h>

#include "Core/gceException.h"
#include "Core/gcePaths.h"

namespace gce
{
    CpuImage::CpuImage() : m_Width(0), m_Height(0), m_NumberOfChannels(0), m_ChannelSizeInBytes(0), m_Pixels(nullptr)
    {
    }

    CpuImage::CpuImage(int width, int height, int numberOfChannels, int channelSizeInBytes)
        : m_Width(width), m_Height(height), m_NumberOfChannels(numberOfChannels), m_ChannelSizeInBytes(channelSizeInBytes)
    {
        auto sizeInBytes = GetTotalSizeInBytes();
        m_Pixels = new uint8_t[sizeInBytes];
    }

    CpuImage::~CpuImage()
    {
        Clear();
    }

    CpuImage::CpuImage(const CpuImage& other)
        : m_Width(other.m_Width),
          m_Height(other.m_Height),
          m_NumberOfChannels(other.m_NumberOfChannels),
          m_ChannelSizeInBytes(other.m_ChannelSizeInBytes)
    {
        auto sizeInBytes = GetTotalSizeInBytes();
        m_Pixels = new uint8_t[sizeInBytes];
        std::memcpy(m_Pixels, other.m_Pixels, sizeInBytes);
    }

    CpuImage& CpuImage::operator=(const CpuImage& other)
    {
        if (this != &other)
        {
            Clear();

            m_Width = other.m_Width;
            m_Height = other.m_Height;
            m_NumberOfChannels = other.m_NumberOfChannels;
            m_ChannelSizeInBytes = other.m_ChannelSizeInBytes;

            auto sizeInBytes = GetTotalSizeInBytes();
            m_Pixels = new uint8_t[sizeInBytes];
            std::memcpy(m_Pixels, other.m_Pixels, sizeInBytes);
        }
        return *this;
    }

    CpuImage::CpuImage(CpuImage&& other) noexcept
        : m_Width(other.m_Width),
          m_Height(other.m_Height),
          m_NumberOfChannels(other.m_NumberOfChannels),
          m_ChannelSizeInBytes(other.m_ChannelSizeInBytes),
          m_Pixels(other.m_Pixels)
    {
        other.m_Width = 0;
        other.m_Height = 0;
        other.m_NumberOfChannels = 0;
        other.m_ChannelSizeInBytes = 0;
        other.m_Pixels = nullptr;
    }

    CpuImage& CpuImage::operator=(CpuImage&& other) noexcept
    {
        if (this != &other)
        {
            Clear();

            m_Width = other.m_Width;
            m_Height = other.m_Height;
            m_NumberOfChannels = other.m_NumberOfChannels;
            m_ChannelSizeInBytes = other.m_ChannelSizeInBytes;
            m_Pixels = other.m_Pixels;

            other.m_Width = 0;
            other.m_Height = 0;
            other.m_NumberOfChannels = 0;
            other.m_ChannelSizeInBytes = 0;
            other.m_Pixels = nullptr;
        }
        return *this;
    }

    bool CpuImage::LoadFromDisk(const std::filesystem::path& path, bool flipVertically, int forcedChannelCount)
    {
        Clear();

        if (stbi_is_16_bit(path.string().c_str()))
        {
            return Load16Bit(path, flipVertically, forcedChannelCount);
        }

        if (stbi_is_hdr(path.string().c_str()))
        {
            return Load32Bit(path, flipVertically, forcedChannelCount);
        }

        return Load8Bit(path, flipVertically, forcedChannelCount);
    }

    bool CpuImage::Empty() const
    {
        return m_Pixels == nullptr;
    }

    void CpuImage::Clear()
    {
        if (m_Pixels)
        {
            stbi_image_free(m_Pixels);
            m_Pixels = nullptr;

            m_Width = 0;
            m_Height = 0;
            m_NumberOfChannels = 0;
            m_ChannelSizeInBytes = 0;
        }
    }

    int CpuImage::GetWidth() const
    {
        return m_Width;
    }

    int CpuImage::GetHeight() const
    {
        return m_Height;
    }

    int CpuImage::GetNumberOfChannels() const
    {
        return m_NumberOfChannels;
    }

    int CpuImage::GetChannelSizeInBytes() const
    {
        return m_ChannelSizeInBytes;
    }

    uint64_t CpuImage::GetTotalSizeInBytes() const
    {
        return static_cast<uint64_t>(m_Width) * static_cast<uint64_t>(m_Height) * static_cast<uint64_t>(m_NumberOfChannels) *
               static_cast<uint64_t>(m_ChannelSizeInBytes);
    }

    CpuBufferView CpuImage::GetCpuBufferView() const
    {
        return CpuBufferView(m_Pixels, GetTotalSizeInBytes());
    }

    bool CpuImage::Load8Bit(const std::filesystem::path& path, bool flipVertically = false, int forcedChannelCount = 4)
    {
        m_ChannelSizeInBytes = 1;

        stbi_set_flip_vertically_on_load(flipVertically);

        m_Pixels = stbi_load(gce::Paths::Resolve(path).string().c_str(), &m_Width, &m_Height, &m_NumberOfChannels, forcedChannelCount);
        if (!m_Pixels)
        {
            return false;
        }

        if (forcedChannelCount > 0)
        {
            m_NumberOfChannels = forcedChannelCount;
        }

        return true;
    }

    bool CpuImage::Load16Bit(const std::filesystem::path& /*path*/, bool /*flipVertically = false*/, int /*forcedChannelCount = 4*/)
    {
        // Not implemented yet.
        return false;
    }

    bool CpuImage::Load32Bit(const std::filesystem::path& /*path*/, bool /*flipVertically = false*/, int /*forcedChannelCount = 4*/)
    {
        // Not implemented yet.
        return false;
    }
}  // namespace gce