#pragma once

#include <string>
#include <vector>

namespace gce
{
    struct MaterialComponent
    {
        public:
            MaterialComponent() : m_Names({"Engine_DefaultMaterial"})
            {
            }

            MaterialComponent(size_t size) : m_Names(size)
            {

            }

            MaterialComponent(const std::string& name) : m_Names({name})
            {
            }

            std::vector<std::string> m_Names;
    };
}  // namespace gce