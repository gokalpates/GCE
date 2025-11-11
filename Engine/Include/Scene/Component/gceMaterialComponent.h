#pragma once

#include <vector>

#include "Core/gceResourceReference.h"

namespace gce
{
    struct MaterialComponent
    {
        public:
            MaterialComponent() : m_Materials({{"Engine_DefaultMaterial"}})
            {
            }

            MaterialComponent(size_t size) : m_Materials(size)
            {
            }

            MaterialComponent(const std::string& name) : m_Materials({name})
            {
            }

            std::vector<ResourceReference> m_Materials;
    };
}  // namespace gce