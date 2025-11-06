#include "Core/gcePathService.h"

namespace gce
{
    PathService::PathService(const ServiceConfiguration& configuration) : m_ProjectDirectory(configuration.m_ProjectDirectory)
    {
    }

    const std::filesystem::path& PathService::GetProjectDirectory() const
    {
        return m_ProjectDirectory;
    }

    std::filesystem::path PathService::Resolve(const std::filesystem::path& relativePath)
    {
        return (m_ProjectDirectory / relativePath).make_preferred();
    }

    bool PathService::IsInsideProjectDirectory(const std::filesystem::path& path)
    {
        auto normalizedBase = std::filesystem::weakly_canonical(m_ProjectDirectory);
        auto normalizedSub = std::filesystem::weakly_canonical(path);

        auto mismatchPair =
            std::mismatch(normalizedBase.begin(), normalizedBase.end(), normalizedSub.begin(), normalizedSub.end());

        return mismatchPair.first == normalizedBase.end();
    }

    std::optional<std::filesystem::path> PathService::GetPathRelativeToProjectDirectory(const std::filesystem::path& path)
    {
        if (!IsInsideProjectDirectory(path))
        {
            return std::nullopt;
        }

        auto normalizedBase = std::filesystem::weakly_canonical(m_ProjectDirectory);
        auto normalizedPath = std::filesystem::weakly_canonical(path);

        return std::filesystem::relative(normalizedPath, normalizedBase);
    }
}  // namespace gce