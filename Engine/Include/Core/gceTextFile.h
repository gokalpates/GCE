#pragma once

#include <string>
#include <filesystem>

namespace gce
{
    class TextFile
    {
        public:
            bool LoadFromDisk(const std::filesystem::path& path);
            bool WriteToDisk(const std::filesystem::path& path);

            const std::string& GetText() const;
            std::string& GetText();

        private:
            std::string m_Text;
    };
}  // namespace gce