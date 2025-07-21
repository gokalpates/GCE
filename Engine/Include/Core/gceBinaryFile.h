#pragma once

#include <vector>
#include <filesystem>

namespace gce
{
    class BinaryFile
    {
        public:
            bool LoadFromDisk(const std::filesystem::path& fullPath);

            const std::vector<uint8_t>& GetData() const;
            std::vector<uint8_t>& GetData();

        private:
            std::vector<uint8_t> m_Data;
    };
}  // namespace gce