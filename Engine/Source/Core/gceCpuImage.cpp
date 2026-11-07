#include "Core/gceCpuImage.h"

#include <stb_image.h>

#include "Core/gceException.h"
#include "Core/gceCoreUtilities.h"

namespace gce
{
    CpuImage::CpuImage() : m_Size(0), m_PixelFormat(PixelFormat::Unknown), m_Pixels(nullptr)
    {
    }

    CpuImage::~CpuImage()
    {
        Clear();
    }

    CpuImage::CpuImage(const CpuImage& other) : m_Size(other.m_Size), m_PixelFormat(other.m_PixelFormat)
    {
        const auto sizeInBytes = GetTotalSizeInBytes();
        m_Pixels = std::malloc(sizeInBytes);
        std::memcpy(m_Pixels, other.m_Pixels, sizeInBytes);
    }

    CpuImage& CpuImage::operator=(const CpuImage& other)
    {
        if (this != &other)
        {
            Clear();

            m_Size = other.m_Size;
            m_PixelFormat = other.m_PixelFormat;

            const auto sizeInBytes = GetTotalSizeInBytes();
            m_Pixels = std::malloc(sizeInBytes);
            std::memcpy(m_Pixels, other.m_Pixels, sizeInBytes);
        }
        return *this;
    }

    CpuImage::CpuImage(CpuImage&& other) noexcept
        : m_Size(other.m_Size), m_PixelFormat(other.m_PixelFormat), m_Pixels(other.m_Pixels)
    {
        other.m_Size = glm::ivec2(0);
        other.m_PixelFormat = PixelFormat::Unknown;
        other.m_Pixels = nullptr;
    }

    CpuImage& CpuImage::operator=(CpuImage&& other) noexcept
    {
        if (this != &other)
        {
            Clear();

            m_Size = other.m_Size;
            m_PixelFormat = other.m_PixelFormat;
            m_Pixels = other.m_Pixels;

            other.m_Size = glm::ivec2(0);
            other.m_PixelFormat = PixelFormat::Unknown;
            other.m_Pixels = nullptr;
        }
        return *this;
    }

    bool CpuImage::Create(glm::ivec2 size, PixelFormat pixelFormat)
    {
        Clear();

        if (size.x < 1 || size.y < 1)
        {
            return false;
        }

        if (pixelFormat == PixelFormat::Unknown)
        {
            return false;
        }

        m_Size = size;
        m_PixelFormat = pixelFormat;

        const auto sizeInBytes = GetTotalSizeInBytes();
        m_Pixels = std::malloc(sizeInBytes);

        return true;
    }

    bool CpuImage::SetData(const CpuBufferView& buffer)
    {
        if (!m_Pixels)
        {
            return false;
        }

        if (buffer.GetSizeInBytes() != GetTotalSizeInBytes())
        {
            return false;
        }

        std::memcpy(m_Pixels, buffer.GetData(), buffer.GetSizeInBytes());
        return true;
    }

    bool CpuImage::SetData(const void* data, uint64_t size)
    {
        if (!m_Pixels)
        {
            return false;
        }

        if (size != GetTotalSizeInBytes())
        {
            return false;
        }

        std::memcpy(m_Pixels, data, size);
        return true;
    }

    bool CpuImage::LoadFromDisk(const std::filesystem::path& path, bool sRGB, bool flipVertically)
    {
        Clear();

        if (stbi_is_16_bit(path.generic_string().c_str()))
        {
            return Load16Bit(path, flipVertically);
        }

        if (stbi_is_hdr(path.generic_string().c_str()))
        {
            return Load32Bit(path, flipVertically);
        }

        return Load8Bit(path, sRGB, flipVertically);
    }

    bool CpuImage::Empty() const
    {
        return m_Pixels == nullptr;
    }

    void CpuImage::Clear()
    {
        if (m_Pixels)
        {
            std::free(m_Pixels);
            m_Pixels = nullptr;

            m_Size = glm::ivec2(0u);
            m_PixelFormat = PixelFormat::Unknown;
        }
    }

    glm::ivec2 CpuImage::GetSize() const
    {
        return m_Size;
    }

    PixelFormat CpuImage::GetPixelFormat() const
    {
        return m_PixelFormat;
    }

    uint64_t CpuImage::GetTotalSizeInBytes() const
    {
        return static_cast<uint64_t>(m_Size.x) * static_cast<uint64_t>(m_Size.y) *
               static_cast<uint64_t>(core::utils::GetPixelSizeInBytes(m_PixelFormat));
    }

    CpuBufferView CpuImage::GetCpuBufferView() const
    {
        return CpuBufferView(m_Pixels, GetTotalSizeInBytes());
    }

    bool CpuImage::ReinterpretPixelFormat(PixelFormat pixelFormat)
    {
        if (Empty())
        {
            return false;
        }

        if (core::utils::GetChannelCount(m_PixelFormat) != core::utils::GetChannelCount(pixelFormat))
        {
            return false;
        }

        if (core::utils::GetPixelSizeInBytes(m_PixelFormat) != core::utils::GetPixelSizeInBytes(pixelFormat))
        {
            return false;
        }

        m_PixelFormat = pixelFormat;
        return true;
    }

    bool CpuImage::Load8Bit(const std::filesystem::path& path, bool sRGB, bool flipVertically)
    {
        const std::string pathString = path.generic_string();
        const char* pathPointer = pathString.c_str();

        int actualChannels = 0;
        if (stbi_info(pathPointer, &m_Size.x, &m_Size.y, &actualChannels) == 0)
        {
            return false;
        }

        int forcedChannels = 0;
        switch (actualChannels)
        {
            case 1:
                forcedChannels = 1;
                break;
            case 2:
                forcedChannels = 2;
                break;
            case 3:
                forcedChannels = 4;
                break;
            case 4:
                forcedChannels = 4;
                break;
            default:
                return false;
        }

        stbi_set_flip_vertically_on_load(flipVertically);

        m_Pixels = stbi_load(pathPointer, &m_Size.x, &m_Size.y, &actualChannels, forcedChannels);
        if (!m_Pixels)
        {
            return false;
        }

        const int finalChannels = forcedChannels;

        constexpr int kBitDepth = 8;
        DeterminePixelFormat(finalChannels, kBitDepth, sRGB);

        return true;
    }

    bool CpuImage::Load16Bit(const std::filesystem::path& /*path*/, bool /*flipVertically*/
    )
    {
        // Not implemented yet.
        return false;
    }

    bool CpuImage::Load32Bit(const std::filesystem::path& /*path*/, bool /*flipVertically*/)
    {
        // Not implemented yet.
        return false;
    }

    void CpuImage::DeterminePixelFormat(int numberOfChannels, int bitDepth, bool sRGB)
    {
        m_PixelFormat = PixelFormat::Unknown;

        if (bitDepth == 8)
        {
            if (numberOfChannels == 4)
            {
                m_PixelFormat = sRGB ? PixelFormat::Rgba8_Srgb : PixelFormat::Rgba8_Unorm;
            }
            else if (numberOfChannels == 2)
            {
                m_PixelFormat = sRGB ? PixelFormat::Rg8_Srgb : PixelFormat::Rg8_Unorm;
            }
            else if (numberOfChannels == 1)
            {
                m_PixelFormat = sRGB ? PixelFormat::R8_Srgb : PixelFormat::R8_Unorm;
            }
        }
        else if (bitDepth == 16)
        {
            if (numberOfChannels == 4)
            {
                m_PixelFormat = PixelFormat::Rgba16_Unorm;
            }
            else if (numberOfChannels == 2)
            {
                m_PixelFormat = PixelFormat::Rg16_Unorm;
            }
            else if (numberOfChannels == 1)
            {
                m_PixelFormat = PixelFormat::R16_Unorm;
            }
        }
        else if (bitDepth == 32)
        {
            if (numberOfChannels == 4)
            {
                m_PixelFormat = PixelFormat::Rgba32_Float;
            }
            else if (numberOfChannels == 2)
            {
                m_PixelFormat = PixelFormat::Rg32_Float;
            }
            else if (numberOfChannels == 1)
            {
                m_PixelFormat = PixelFormat::R32_Float;
            }
        }
    }
}  // namespace gce