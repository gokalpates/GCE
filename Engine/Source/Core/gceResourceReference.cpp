#include "Core/gceResourceReference.h"

namespace gce
{
    ResourceReference::ResourceReference()
    {
    }

    ResourceReference::ResourceReference(const std::string& name) : m_Name(name)
    {
    }

    ResourceReference::ResourceReference(const std::string& name, const std::filesystem::path& source)
        : m_Name(name), m_Source(source)
    {
    }
}  // namespace gce