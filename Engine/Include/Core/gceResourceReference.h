#pragma once

#include <string>
#include <optional>
#include <filesystem>

namespace gce
{
    class ResourceReference
    {
        public:
            ResourceReference();
            ResourceReference(const std::string& name);
            ResourceReference(const std::string& name, const std::filesystem::path& source);

            std::string m_Name;
            std::optional<std::filesystem::path> m_Source;
    };
}  // namespace gce