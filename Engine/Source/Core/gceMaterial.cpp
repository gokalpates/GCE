#include "Core/gceMaterial.h"

#include "Core/gceException.h"

namespace gce
{
    Material& Material::SetTexture(const std::string& name, const std::string& texture)
    {
        m_Textures[name] = texture;
        return *this;
    }

    Material& Material::SetProperty(const std::string& name, const MaterialProperty& property)
    {
        m_Properties[name] = property;
        return *this;
    }

    bool Material::HasTexture(const std::string& name) const
    {
        return m_Textures.find(name) != m_Textures.end();
    }

    bool Material::HasProperty(const std::string& name) const
    {
        return m_Properties.find(name) != m_Properties.end();
    }

    bool Material::Empty() const
    {
        return m_Properties.empty() && m_Textures.empty();
    }

    std::string& Material::GetTexture(const std::string& name)
    {
        auto it = m_Textures.find(name);
        if (it == m_Textures.end())
        {
            GCE_THROW_EXCEPTION;
        }
        return it->second;
    }

    MaterialProperty& Material::GetProperty(const std::string& name)
    {
        auto it = m_Properties.find(name);
        if (it == m_Properties.end())
        {
            GCE_THROW_EXCEPTION;
        }
        return it->second;
    }

    void Material::RemoveTexture(const std::string& name)
    {
        m_Textures.erase(name);
    }

    void Material::RemoveProperty(const std::string& name)
    {
        m_Properties.erase(name);
    }
}  // namespace gce