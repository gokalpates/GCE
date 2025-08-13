#pragma once

#include <functional>

#include <entt/entt.hpp>
#include <nlohmann/json.hpp>

namespace gce
{
    struct ComponentSerializer
    {
            std::function<bool(const entt::registry&, entt::entity)> m_HasComponent;
            std::function<void(const entt::registry&, entt::entity, nlohmann::json& json)> m_SerializeComponent;
            std::function<void(entt::registry&, entt::entity, const nlohmann::json& json)> m_DeserializeComponent;
    };
}  // namespace gce