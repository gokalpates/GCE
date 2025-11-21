#pragma once

#include <functional>

#include <entt/entt.hpp>
#include <nlohmann/json.hpp>

namespace gce
{
    struct ComponentSerializer
    {
            std::function<bool(const entt::registry&, entt::entity)> m_CanSerialize;
            std::function<void(const entt::registry&, entt::entity, nlohmann::json&)> m_Serialize;

            std::function<void(const nlohmann::json&, std::vector<std::filesystem::path>&)> m_CollectResources;

            std::function<bool(const nlohmann::json&)> m_CanDeserialize;
            std::function<void(entt::registry&, entt::entity, const nlohmann::json&)> m_Deserialize;
    };
}  // namespace gce