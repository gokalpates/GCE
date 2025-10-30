#pragma once

#include <string>
#include <filesystem>

namespace gce
{
    struct ServiceConfiguration
    {
            ServiceConfiguration();

            int m_ArgumentCount;
            char** m_ArgumentValues;

            std::string m_WindowTitle;
            int m_WindowWidth;
            int m_WindowHeight;

            std::filesystem::path m_ProjectPath;
    };
}  // namespace gce