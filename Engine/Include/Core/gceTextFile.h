#pragma once

#include <string>
#include <filesystem>

namespace gce
{
    class TextFile
    {
        public:
            bool LoadFromDisk(const std::filesystem::path& fullPath);

            const std::string& GetText() const;
            std::string& GetText();

        private:
            std::string m_Text;
    };
}  // namespace gce