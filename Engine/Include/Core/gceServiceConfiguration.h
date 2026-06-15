#pragma once

#include <string>
#include <filesystem>

namespace gce
{
    struct ServiceConfiguration
    {
            ServiceConfiguration();

            bool m_CoreServiceCommandLineParsing;
            int m_ArgumentCount;
            const char* const* m_ArgumentValues;

            std::string m_WindowTitle;
            int m_WindowWidth;
            int m_WindowHeight;

            std::filesystem::path m_ProjectDirectory;
    };
}  // namespace gce