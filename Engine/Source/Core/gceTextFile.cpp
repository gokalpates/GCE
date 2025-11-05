#include "Core/gceTextFile.h"

#include <fstream>

#include "Core/gcePaths.h"

namespace gce
{
    bool TextFile::LoadFromDisk(const std::filesystem::path& path)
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

        m_Text.resize(static_cast<size_t>(sizeInBytes));
        stream.seekg(0, std::ios::beg);
        stream.read(m_Text.data(), sizeInBytes);

        return stream.good();
    }

    const std::string& TextFile::GetText() const
    {
        return m_Text;
    }

    std::string& TextFile::GetText()
    {
        return m_Text;
    }
}  // namespace gce