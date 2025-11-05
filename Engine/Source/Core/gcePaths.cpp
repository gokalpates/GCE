#include "Core/gcePaths.h"

namespace gce
{
    std::filesystem::path Paths::s_ProjectRoot = {};

    void Paths::SetProjectPath(const std::filesystem::path& path)
    {
        s_ProjectRoot = std::filesystem::absolute(path);
    }

    const std::filesystem::path& Paths::GetProjectPath()
    {
        return s_ProjectRoot;
    }

    std::filesystem::path Paths::Resolve(const std::filesystem::path& relativePath)
    {
        return (s_ProjectRoot / relativePath).make_preferred();
    }
}  // namespace gce