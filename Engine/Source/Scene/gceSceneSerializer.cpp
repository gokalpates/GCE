#include "Scene/gceSceneSerializer.h"

#include "Rendering/gceRenderingUtilities.h"
#include "Scene/Component/gceIdentifierComponent.h"
#include "Scene/Component/gceHierarchyComponent.h"
#include "Scene/Component/gceTransformComponent.h"
#include "Scene/Component/gceMeshComponent.h"
#include "Scene/Component/gceMaterialComponent.h"
#include "Scene/Component/gceRendererComponent.h"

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
                if (componentSerializer.second.m_CanSerialize(registry, entity))
                {
                    nlohmann::json componentJson;
                    componentSerializer.second.m_Serialize(registry, entity, componentJson);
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
            [](const entt::registry& registry, entt::entity entity) -> bool { return true; },

            [](const entt::registry& registry, entt::entity entity, nlohmann::json& json)
            {
                const auto& identifierComponent = registry.get<IdentifierComponent>(entity);
                json["ID"] = static_cast<uint32_t>(entity);
                json["Name"] = identifierComponent.m_Name;
            },

            [](const nlohmann::json& json) -> bool { return false; },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json) {

            }};

        m_ComponentSerializers["HierarchyComponent"] = {
            [](const entt::registry& registry, entt::entity entity) -> bool { return true; },

            [](const entt::registry& registry, entt::entity entity, nlohmann::json& json)
            {
                const auto& hierarchyComponent = registry.get<HierarchyComponent>(entity);
                json["Parent"] = static_cast<uint32_t>(hierarchyComponent.m_Parent);
                json["DepthLevel"] = hierarchyComponent.m_DepthLevel;
            },

            [](const nlohmann::json& json) -> bool { return false; },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json) {

            }};

        m_ComponentSerializers["TransformComponent"] = {
            [](const entt::registry& registry, entt::entity entity) -> bool { return true; },

            [](const entt::registry& registry, entt::entity entity, nlohmann::json& json)
            {
                const auto& transformComponent = registry.get<TransformComponent>(entity);

                json["LocalPosition"] = {transformComponent.m_LocalPosition.x, transformComponent.m_LocalPosition.y,
                                         transformComponent.m_LocalPosition.z};

                json["LocalRotation"] = {transformComponent.m_LocalRotation.x, transformComponent.m_LocalRotation.y,
                                         transformComponent.m_LocalRotation.z};

                json["LocalScale"] = {transformComponent.m_LocalScale.x, transformComponent.m_LocalScale.y,
                                      transformComponent.m_LocalScale.z};
            },

            [](const nlohmann::json& json) -> bool { return false; },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json) {

            }};

        m_ComponentSerializers["MeshComponent"] = {
            [](const entt::registry& registry, entt::entity entity) -> bool { return registry.any_of<MeshComponent>(entity); },

            [](const entt::registry& registry, entt::entity entity, nlohmann::json& json)
            {
                const auto& meshComponent = registry.get<MeshComponent>(entity);

                for (auto& meshReference : meshComponent.m_Meshes)
                {
                    nlohmann::json meshReferenceJson;

                    meshReferenceJson["Name"] = meshReference.m_Name;
                    if (meshReference.m_Source.has_value())
                    {
                        meshReferenceJson["Source"] = meshReference.m_Source.value();
                    }

                    json["Meshes"].push_back(meshReferenceJson);
                }
            },

            [](const nlohmann::json& json) -> bool { return false; },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json) {

            }};

        m_ComponentSerializers["MaterialComponent"] = {
            [](const entt::registry& registry, entt::entity entity) -> bool
            { return registry.any_of<MaterialComponent>(entity); },

            [](const entt::registry& registry, entt::entity entity, nlohmann::json& json)
            {
                const auto& materialComponent = registry.get<MaterialComponent>(entity);

                for (auto& materialReference : materialComponent.m_Materials)
                {
                    nlohmann::json materialReferenceJson;

                    materialReferenceJson["Name"] = materialReference.m_Name;
                    if (materialReference.m_Source.has_value())
                    {
                        materialReferenceJson["Source"] = materialReference.m_Source.value();
                    }

                    json["Materials"].push_back(materialReferenceJson);
                }
            },

            [](const nlohmann::json& json) -> bool { return false; },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json) {

            }};

        m_ComponentSerializers["MaterialComponent"] = {
            [](const entt::registry& registry, entt::entity entity) -> bool
            { return registry.any_of<MaterialComponent>(entity); },

            [](const entt::registry& registry, entt::entity entity, nlohmann::json& json)
            {
                const auto& materialComponent = registry.get<MaterialComponent>(entity);

                for (auto& materialReference : materialComponent.m_Materials)
                {
                    nlohmann::json materialReferenceJson;

                    materialReferenceJson["Name"] = materialReference.m_Name;
                    if (materialReference.m_Source.has_value())
                    {
                        materialReferenceJson["Source"] = materialReference.m_Source.value();
                    }

                    json["Materials"].push_back(materialReferenceJson);
                }
            },

            [](const nlohmann::json& json) -> bool { return false; },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json) {

            }};

        m_ComponentSerializers["RendererComponent"] = {
            [](const entt::registry& registry, entt::entity entity) -> bool
            { return registry.any_of<RendererComponent>(entity); },

            [](const entt::registry& registry, entt::entity entity, nlohmann::json& json)
            {
                const auto& rendererComponent = registry.get<RendererComponent>(entity);

                for (auto& shadingModel : rendererComponent.m_ShadingModels)
                {
                    nlohmann::json shadingModelJson;

                    shadingModelJson["Model"] = rendering::utils::GetShadingModelString(shadingModel);

                    json["ShadingModels"].push_back(shadingModelJson);
                }
            },

            [](const nlohmann::json& json) -> bool { return false; },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json) {

            }};
    }
}  // namespace gce