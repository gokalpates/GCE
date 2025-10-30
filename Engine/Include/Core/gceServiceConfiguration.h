#pragma once

namespace gce
{
    struct ServiceConfiguration
    {
            ServiceConfiguration();

            int m_ArgumentCount;
            char** m_ArgumentValues;
    };
}  // namespace gce