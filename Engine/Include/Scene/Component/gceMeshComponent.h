#pragma once

#include <vector>

#include "Core/gceResourceReference.h"

namespace gce
{
    struct MeshComponent
    {
        public:
            MeshComponent() : m_Meshes({{"Engine_CubeMesh"}})
            {
            }

            MeshComponent(size_t size) : m_Meshes(size)
            {
            }

            MeshComponent(const std::string& name) : m_Meshes({name})
            {
            }

            std::vector<ResourceReference> m_Meshes;
    };
}  // namespace gce