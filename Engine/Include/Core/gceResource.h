#pragma once

#include <optional>
#include <filesystem>

namespace gce
{
    template <typename T>
    class Resource
    {
        public:
            std::optional<std::filesystem::path> m_Source;
            T m_Resource;
    };
}  // namespace gce