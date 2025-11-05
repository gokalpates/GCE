#include "Core/gceBinaryFile.h"

#include <fstream>

#include "Core/gcePaths.h"

namespace gce
{
    bool BinaryFile::LoadFromDisk(const std::filesystem::path& path)
    {
        std::ifstream stream(gce::Paths::Resolve(path), std::ios::in | std::ios::binary);
        if (!stream)
        {
            return false;
        }

        stream.seekg(0, std::ios::end);
        std::streamsize sizeInBytes = stream.tellg();
        if (sizeInBytes < 0)
        {
            return false;
        }

        m_Data.resize(static_cast<size_t>(sizeInBytes));

        stream.seekg(0, std::ios::beg);
        stream.read(reinterpret_cast<char*>(m_Data.data()), sizeInBytes);

        return stream.good();
    }

    const std::vector<uint8_t>& BinaryFile::GetData() const
    {
        return m_Data;
    }

    std::vector<uint8_t>& BinaryFile::GetData()
    {
        return m_Data;
    }
}  // namespace gce