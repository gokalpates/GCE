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

    void SceneSerializer::Serialize(const Scene& scene, TextFile& outputJson) const
    {
        const auto& registry = scene.GetRegistry();

        nlohmann::json mainJson;
        mainJson["SceneName"] = scene.GetSceneName();

        auto systemName = scene.GetSystemName();
        if (systemName)
        {
            mainJson["SceneSystem"] = systemName.value();
        }

        auto entities = registry.view<IdentifierComponent>();
        for (const auto& entity : entities)
        {
            nlohmann::json entityJson;
            entityJson["EntityID"] = entity;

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

    void SceneSerializer::Deserialize(Scene& scene, const TextFile& inputJson) const
    {
        auto& registry = scene.GetRegistry();

        nlohmann::json mainJson = nlohmann::json::parse(inputJson.GetText());

        scene.Clear();
        scene.SetSceneName(mainJson["SceneName"]);

        if (mainJson.contains("SceneSystem"))
        {
            scene.SetSystemName(mainJson["SceneSystem"]);
        }

        for (auto& entityJson : mainJson["Entities"])
        {
            entt::entity entity = scene.CreateEntityFromSerializedID(entityJson["EntityID"]);

            for (auto& componentSerializer : m_ComponentSerializers)
            {
                if (componentSerializer.second.m_CanDeserialize(entityJson))
                {
                    componentSerializer.second.m_Deserialize(registry, entity, entityJson);
                }
            }
        }
    }

    void SceneSerializer::RegisterEngineComponentSerializers()
    {
        m_ComponentSerializers["IdentifierComponent"] = {
            [](const entt::registry& /*registry*/, entt::entity /*entity*/) -> bool { return true; },

            [](const entt::registry& registry, entt::entity entity, nlohmann::json& json)
            {
                const auto& identifierComponent = registry.get<IdentifierComponent>(entity);

                json["Name"] = identifierComponent.m_Name;
            },

            [](const nlohmann::json& /*json*/) -> bool { return true; },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json)
            {
                const auto& identifierComponentJson = json["IdentifierComponent"];

                registry.emplace<IdentifierComponent>(entity, identifierComponentJson["Name"]);
            }};

        m_ComponentSerializers["HierarchyComponent"] = {
            [](const entt::registry& /*registry*/, entt::entity /*entity*/) -> bool { return true; },

            [](const entt::registry& registry, entt::entity entity, nlohmann::json& json)
            {
                const auto& hierarchyComponent = registry.get<HierarchyComponent>(entity);

                json["ParentID"] = static_cast<uint32_t>(hierarchyComponent.m_Parent);
                json["DepthLevel"] = hierarchyComponent.m_DepthLevel;
            },

            [](const nlohmann::json& /*json*/) -> bool { return true; },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json)
            {
                const auto& hierarchyComponentJson = json["HierarchyComponent"];

                registry.emplace<HierarchyComponent>(entity, hierarchyComponentJson["ParentID"],
                                                     hierarchyComponentJson["DepthLevel"]);
            }};

        m_ComponentSerializers["TransformComponent"] = {
            [](const entt::registry& /*registry*/, entt::entity /*entity*/) -> bool { return true; },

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

            [](const nlohmann::json& /*json*/) -> bool { return true; },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json)
            {
                const auto& transformComponentJson = json["TransformComponent"];

                const auto& localPositionJson = transformComponentJson["LocalPosition"];
                auto position = glm::dvec3(localPositionJson[0].get<double>(), localPositionJson[1].get<double>(),
                                           localPositionJson[2].get<double>());

                const auto& localRotationJson = transformComponentJson["LocalRotation"];
                auto rotation = glm::dvec3(localRotationJson[0].get<double>(), localRotationJson[1].get<double>(),
                                           localRotationJson[2].get<double>());

                const auto& localScaleJson = transformComponentJson["LocalScale"];
                auto scale = glm::dvec3(localScaleJson[0].get<double>(), localScaleJson[1].get<double>(),
                                        localScaleJson[2].get<double>());

                registry.emplace<TransformComponent>(entity, position, rotation, scale);
            }};

        m_ComponentSerializers["MeshComponent"] = {
            [](const entt::registry& registry, entt::entity entity) -> bool { return registry.any_of<MeshComponent>(entity); },

            [](const entt::registry& registry, entt::entity entity, nlohmann::json& json)
            {
                const auto& meshComponent = registry.get<MeshComponent>(entity);

                for (const auto& meshReference : meshComponent.m_Meshes)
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

            [](const nlohmann::json& json) -> bool { return json.contains("MeshComponent"); },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json)
            {
                const auto& meshComponentJson = json["MeshComponent"];
                const auto& meshReferencesJson = meshComponentJson["Meshes"];

                constexpr size_t defaultMeshCount = 0u;
                auto& meshComponent = registry.emplace<MeshComponent>(entity, defaultMeshCount);

                for (const auto& meshReferenceJson : meshReferencesJson)
                {
                    if (meshReferenceJson.contains("Source"))
                    {
                        meshComponent.m_Meshes.emplace_back(meshReferenceJson["Name"], meshReferenceJson["Source"]);
                    }
                    else
                    {
                        meshComponent.m_Meshes.emplace_back(meshReferenceJson["Name"]);
                    }
                }

                meshComponent.m_Meshes.shrink_to_fit();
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

            [](const nlohmann::json& json) -> bool { return json.contains("MaterialComponent"); },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json)
            {
                const auto& materialComponentJson = json["MaterialComponent"];
                const auto& materialReferencesJson = materialComponentJson["Materials"];

                constexpr size_t defaultMaterialCount = 0u;
                auto& materialComponent = registry.emplace<MaterialComponent>(entity, defaultMaterialCount);

                for (const auto& materialReferenceJson : materialReferencesJson)
                {
                    if (materialReferenceJson.contains("Source"))
                    {
                        materialComponent.m_Materials.emplace_back(materialReferenceJson["Name"],
                                                                   materialReferenceJson["Source"]);
                    }
                    else
                    {
                        materialComponent.m_Materials.emplace_back(materialReferenceJson["Name"]);
                    }
                }

                materialComponent.m_Materials.shrink_to_fit();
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

            [](const nlohmann::json& json) -> bool { return json.contains("RendererComponent"); },

            [](entt::registry& registry, entt::entity entity, const nlohmann::json& json)
            {
                const auto& rendererComponentJson = json["RendererComponent"];
                const auto& shadingModelsJson = rendererComponentJson["ShadingModels"];

                constexpr size_t defaultShadingModelCount = 0u;
                auto& rendererComponent = registry.emplace<RendererComponent>(entity, defaultShadingModelCount);

                for (const auto& shadingModelJson : shadingModelsJson)
                {
                    rendererComponent.m_ShadingModels.emplace_back(
                        rendering::utils::GetShadingModelFromString(shadingModelJson["Model"]));
                }

                rendererComponent.m_ShadingModels.shrink_to_fit();
            }};
    }
}  // namespace gce