#pragma once

#include <variant>
#include <string>
#include <unordered_map>

#include <glm/glm.hpp>

namespace gce
{
    using MaterialProperty = std::variant<float, glm::vec2, glm::vec3, glm::vec4, int32_t, uint32_t>;

    class Material
    {
        public:
            Material& SetTexture(const std::string& name, const std::string& texture);
            Material& SetProperty(const std::string& name, const MaterialProperty& property);

            bool HasTexture(const std::string& name) const;
            bool HasProperty(const std::string& name) const;

            template <typename... Keys>
            bool Has(Keys&&... keys) const
            {
                return ((HasTexture(std::forward<Keys>(keys)) || HasProperty(std::forward<Keys>(keys))) && ...);
            }

            bool Empty() const;

            std::string& GetTexture(const std::string& name);
            MaterialProperty& GetProperty(const std::string& name);

            void RemoveTexture(const std::string& name);
            void RemoveProperty(const std::string& name);

        private:
            std::unordered_map<std::string, std::string> m_Textures;
            std::unordered_map<std::string, MaterialProperty> m_Properties;
    };
}  // namespace gce