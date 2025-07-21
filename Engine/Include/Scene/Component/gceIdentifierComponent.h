#pragma once

#include <string>

namespace gce
{
    struct IdentifierComponent
    {
            IdentifierComponent(const std::string& name) : m_Name(name)
            {
            }

            std::string m_Name;
    };
}  // namespace gce
