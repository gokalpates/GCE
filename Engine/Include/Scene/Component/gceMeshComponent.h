#pragma once

#include <string>
#include <vector>

namespace gce
{
    struct MeshComponent
    {
        public:
            MeshComponent() : m_Names({"Engine_CubeMesh"})
            {
            }

            MeshComponent(size_t size) : m_Names(size)
            {
            }

            MeshComponent(const std::string& name) : m_Names({name})
            {
            }

            std::vector<std::string> m_Names;
    };
}  // namespace gce