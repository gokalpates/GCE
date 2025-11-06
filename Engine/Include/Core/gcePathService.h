#pragma once

#include <optional>
#include <filesystem>

#include "Core/gceServiceConfiguration.h"

namespace gce
{
    class PathService
    {
        public:
            PathService(const ServiceConfiguration& configuration);

            const std::filesystem::path& GetProjectDirectory() const;
            std::filesystem::path Resolve(const std::filesystem::path& relativePath);
            bool IsInsideProjectDirectory(const std::filesystem::path& path);
            std::optional<std::filesystem::path> GetPathRelativeToProjectDirectory(const std::filesystem::path& path);

        private:
            std::filesystem::path m_ProjectDirectory;
    };
}  // namespace gce