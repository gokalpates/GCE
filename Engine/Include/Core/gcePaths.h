#pragma once

#include <filesystem>

namespace gce
{
    class Paths
    {
        public:
            static void SetProjectPath(const std::filesystem::path& path);
            static const std::filesystem::path& GetProjectPath();

            static std::filesystem::path Resolve(const std::filesystem::path& relativePath);

        private:
            static std::filesystem::path s_ProjectRoot;
    };
}  // namespace gce