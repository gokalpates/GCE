#include "Scene/gceSceneSerializer.h"

#include "Scene/Component/gceIdentifierComponent.h"

namespace gce
{
    SceneSerializer::SceneSerializer(const std::unordered_map<std::string, ComponentSerializer>& extraSerializers)
    {
        RegisterEngineComponentSerializers();

        for (const auto& [name, serializer] : extraSerializers)
        {
            m_ComponentSerializers.insert_or_assign(name, serializer);
        }
    }

    void SceneSerializer::Serialize(const Scene& scene, TextFile& outputJson)
    {
        const auto& registry = scene.GetRegistry();

        nlohmann::json mainJson;
        mainJson["SceneName"] = scene.GetName();

        auto entities = registry.view<IdentifierComponent>();
        for (const auto& entity : entities)
        {
            nlohmann::json entityJson;

            for (const auto& componentSerializer : m_ComponentSerializers)
            {
                if (componentSerializer.second.m_HasComponent(registry, entity))
                {
                    nlohmann::json componentJson;
                    componentSerializer.second.m_SerializeComponent(registry, entity, componentJson);
                    entityJson[componentSerializer.first] = componentJson;
                }
            }

            mainJson["Entities"].push_back(entityJson);
        }

        outputJson.GetText() = mainJson.dump(4);
    }

    void SceneSerializer::Deserialize(Scene& scene, const TextFile& inputJson)
    {
    }

    void SceneSerializer::RegisterEngineComponentSerializers()
    {
        m_ComponentSerializers["IdentifierComponent"] = {
            [](const entt::registry& registry, entt::entity entity) -> bool
            { return registry.any_of<IdentifierComponent>(entity); },

            [](const entt::registry& registry, entt::entity entity, nlohmann::json& json)
            {
                const auto& identifierComponent = registry.get<IdentifierComponent>(entity);
                json["Name"] = identifierComponent.m_Name;
            },
            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json) {

            }};
    }
}  // namespace gce