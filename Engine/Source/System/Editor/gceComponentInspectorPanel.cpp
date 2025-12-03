#include "System/Editor/gceComponentInspectorPanel.h"

#include <imgui.h>

#include "Core/gceStateKeys.h"
#include "Core/gceResourceReference.h"
#include "Core/gceMaterialKeys.h"
#include "GUI/gceGUIUtilities.h"
#include "Scene/Component/gceEditorSelectedEntityTag.h"
#include "Scene/Component/gceIdentifierComponent.h"
#include "Scene/Component/gceHierarchyComponent.h"
#include "Scene/Component/gceTransformComponent.h"
#include "Scene/Component/gceLocalTransformDirtyTag.h"
#include "Scene/Component/gceRendererComponent.h"

namespace gce
{
    namespace
    {
        template <typename T>
        void AddComponentMenuItem(const char* label, entt::registry& registry, entt::entity entity)
        {
            const bool hasComponent = registry.all_of<T>(entity);
            if (ImGui::MenuItem(label, nullptr, false, !hasComponent))
            {
                registry.emplace<T>(entity);
            }
        }

        template <typename T>
        void RemoveComponentMenuItem(const char* label, entt::registry& registry, entt::entity entity)
        {
            const bool hasComponent = registry.all_of<T>(entity);
            if (ImGui::MenuItem(label, nullptr, false, hasComponent))
            {
                registry.erase<T>(entity);
            }
        }

        void RenderContextMenuButton(const char* buttonLabel, const char* popupName)
        {
            if (ImGui::SmallButton(buttonLabel))
            {
                ImGui::OpenPopup(popupName);
            }
        }

        bool RenderMeshSelectionContextMenu(ResourceManagerService& resourceManagerService, ResourceReference& mesh)
        {
            bool isMeshChanged = false;

            if (ImGui::BeginPopup("MeshSelectionPopup"))
            {
                std::vector<std::string> meshNames;
                resourceManagerService.GetGpuMeshNames(meshNames);

                if (meshNames.empty())
                {
                    ImGui::Text("No meshes available.");
                }
                else
                {
                    for (const auto& meshName : meshNames)
                    {
                        if (ImGui::Selectable(meshName.c_str()))
                        {
                            mesh.m_Name = meshName;
                            mesh.m_Source = resourceManagerService.GetGpuMesh(meshName).GetSource();

                            isMeshChanged = true;
                        }
                    }
                }

                ImGui::EndPopup();
            }

            return isMeshChanged;
        }

        bool RenderImageSelectionContextMenu(ResourceManagerService& resourceManagerService, ResourceReference& image)
        {
            bool isImageChanged = false;

            if (ImGui::BeginPopup("ImageSelectionPopup"))
            {
                std::vector<std::string> imageNames;
                resourceManagerService.GetGpuImageNames(imageNames);

                if (imageNames.empty())
                {
                    ImGui::Text("No images available.");
                }
                else
                {
                    for (const auto& imageName : imageNames)
                    {
                        if (ImGui::Selectable(imageName.c_str()))
                        {
                            image.m_Name = imageName;
                            image.m_Source = resourceManagerService.GetGpuImage(imageName).GetSource();

                            isImageChanged = true;
                        }
                    }
                }

                ImGui::EndPopup();
            }

            return isImageChanged;
        }

        bool RenderMaterialSelectionContextMenu(ResourceManagerService& resourceManagerService, ResourceReference& material)
        {
            bool isMaterialChanged = false;

            if (ImGui::BeginPopup("MaterialSelectionPopup"))
            {
                std::vector<std::string> materialNames;
                resourceManagerService.GetMaterialNames(materialNames);

                if (materialNames.empty())
                {
                    ImGui::Text("No materials available.");
                }
                else
                {
                    for (const auto& materialName : materialNames)
                    {
                        if (ImGui::Selectable(materialName.c_str()))
                        {
                            material.m_Name = materialName;
                            material.m_Source = resourceManagerService.GetMaterial(materialName).GetSource();

                            isMaterialChanged = true;
                        }
                    }
                }

                ImGui::EndPopup();
            }

            return isMaterialChanged;
        }

        bool RenderShadingModelSelectionContextMenu(ShadingModel& shadingModel)
        {
            bool isShadingModelChanged = false;

            if (ImGui::BeginPopup("ShadingModelSelectionPopup"))
            {
                if (ImGui::Selectable("Unlit Textured"))
                {
                    shadingModel = ShadingModel::UnlitTextured;
                    isShadingModelChanged = true;
                }

                if (ImGui::Selectable("Unlit Colored"))
                {
                    shadingModel = ShadingModel::UnlitColored;
                    isShadingModelChanged = true;
                }

                if (ImGui::Selectable("None"))
                {
                    shadingModel = ShadingModel::None;
                    isShadingModelChanged = true;
                }

                ImGui::EndPopup();
            }

            return isShadingModelChanged;
        }

        void GetShadingModelName(ShadingModel shadingModel, std::string& name)
        {
            switch (shadingModel)
            {
                case ShadingModel::UnlitTextured:
                    name = "Unlit Textured";
                    break;
                case ShadingModel::UnlitColored:
                    name = "Unlit Colored";
                    break;
                case ShadingModel::None:
                default:
                    name = "None";
                    break;
            }
        }
    }  // namespace

    ComponentInspectorPanel::ComponentInspectorPanel(Services& services)
        : m_SceneService(services.GetSceneService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_StateService(services.GetStateService())
    {
    }

    ComponentInspectorPanel::~ComponentInspectorPanel()
    {
    }

    void ComponentInspectorPanel::Initialize()
    {
    }

    void ComponentInspectorPanel::Update()
    {
        auto& activeScene = m_SceneService.GetActiveScene();

        if (ImGui::Begin("Component Inspector"))
        {
            auto& registry = activeScene.GetRegistry();
            auto view = registry.view<EditorSelectedEntityTag>();

            entt::entity selectedEntity = view.front();
            if (selectedEntity == entt::null)
            {
                ImGui::Text("No selected entity found.");
            }
            else
            {
                RenderComponentPanels(registry, selectedEntity);
                RenderWindowContextMenu(registry, selectedEntity);
            }
        }
        ImGui::End();
    }

    void ComponentInspectorPanel::Shutdown()
    {
    }

    void ComponentInspectorPanel::RenderIdentifierComponentPanel(entt::registry& registry, entt::entity selectedEntity)
    {
        if (ImGui::CollapsingHeader("Identifier Component"))
        {
            auto& component = registry.get<IdentifierComponent>(selectedEntity);

            ImGui::PushID("Identifier Component");

            ImGui::InputScalar("ID", ImGuiDataType_U32, &selectedEntity, nullptr, nullptr, nullptr,
                               ImGuiInputTextFlags_ReadOnly);

            gui::utils::InputText("Name", component.m_Name);
            if (ImGui::IsItemActivated())
            {
                m_StateService.Set<bool>(StateKeys::Service::DebugDrawInputEnabled, false);
            }
            if (ImGui::IsItemDeactivated())
            {
                m_StateService.Set<bool>(StateKeys::Service::DebugDrawInputEnabled, true);
            }

            ImGui::PopID();
        }
    }

    void ComponentInspectorPanel::RenderHierarchyComponentPanel(entt::registry& registry, entt::entity selectedEntity)
    {
        if (ImGui::CollapsingHeader("Hierarchy Component"))
        {
            auto& component = registry.get<HierarchyComponent>(selectedEntity);

            ImGui::PushID("Hierarchy Component");
            if (component.m_Parent == entt::null)
            {
                ImGui::Text("Root entity");
            }
            else
            {
                auto& parentIdentifierComponent = registry.get<IdentifierComponent>(component.m_Parent);

                ImGui::Text("Parent: %s", parentIdentifierComponent.m_Name.c_str());
                ImGui::InputInt("Depth level", &component.m_DepthLevel, 1, 100, ImGuiInputTextFlags_ReadOnly);
            }
            ImGui::PopID();
        }
    }

    void ComponentInspectorPanel::RenderTransformComponentPanel(entt::registry& registry, entt::entity selectedEntity)
    {
        if (ImGui::CollapsingHeader("Transform Component"))
        {
            auto& component = registry.get<TransformComponent>(selectedEntity);

            ImGui::PushID("Transform Component");

            bool changed = false;
            changed |= ImGui::InputFloat3("Position", &component.m_LocalPosition[0], "%.6f");
            changed |= ImGui::InputFloat3("Rotation", &component.m_LocalRotation[0], "%.6f");
            changed |= ImGui::InputFloat3("Scale", &component.m_LocalScale[0], "%.6f");

            if (changed)
            {
                registry.emplace_or_replace<LocalTransformDirtyTag>(selectedEntity);
            }

            ImGui::PopID();
        }
    }

    void ComponentInspectorPanel::RenderMeshComponentPanel(entt::registry& registry, entt::entity selectedEntity)
    {
        if (ImGui::CollapsingHeader("Mesh Component"))
        {
            auto& component = registry.get<MeshComponent>(selectedEntity);
            ImGui::PushID("Mesh Component");

            ImGui::Text("Mesh count: %d", static_cast<int>(component.m_Meshes.size()));
            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            ImGui::Separator();

            int deletingIndex = -1;
            for (size_t i = 0; i < component.m_Meshes.size(); ++i)
            {
                ImGui::PushID(static_cast<int>(i));

                auto& mesh = component.m_Meshes[i];

                gui::utils::InputText("Name", mesh.m_Name, ImGuiInputTextFlags_ReadOnly);
                ImGui::SameLine();
                RenderContextMenuButton("Select mesh..", "MeshSelectionPopup");
                RenderMeshSelectionContextMenu(m_ResourceManagerService, mesh);

                ImGui::SameLine();
                if (ImGui::SmallButton("Remove"))
                {
                    deletingIndex = static_cast<int>(i);
                }

                ImGui::PopID();
            }

            ImGui::Separator();
            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            if (ImGui::Button("Add mesh"))
            {
                component.m_Meshes.emplace_back("Engine_CubeMesh");
            }

            if (deletingIndex > -1)
            {
                component.m_Meshes.erase(component.m_Meshes.begin() + deletingIndex);
            }

            ImGui::PopID();
        }
    }

    void ComponentInspectorPanel::RenderMaterialComponentPanel(entt::registry& registry, entt::entity selectedEntity)
    {
        if (ImGui::CollapsingHeader("Material Component"))
        {
            auto& component = registry.get<MaterialComponent>(selectedEntity);
            ImGui::PushID("Material Component");

            ImGui::Text("Material count: %d", static_cast<int>(component.m_Materials.size()));
            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            ImGui::Separator();

            int deletingIndex = -1;
            for (size_t i = 0; i < component.m_Materials.size(); ++i)
            {
                ImGui::PushID(static_cast<int>(i));

                auto& material = component.m_Materials[i];

                gui::utils::InputText("Name", material.m_Name, ImGuiInputTextFlags_ReadOnly);
                ImGui::SameLine();
                RenderContextMenuButton("Select material..", "MaterialSelectionPopup");
                RenderMaterialSelectionContextMenu(m_ResourceManagerService, material);

                ImGui::SameLine();
                if (ImGui::SmallButton("Remove"))
                {
                    deletingIndex = static_cast<int>(i);
                }

                ImGui::PopID();
            }

            ImGui::Separator();
            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            if (ImGui::Button("Add material"))
            {
                component.m_Materials.emplace_back("Engine_DefaultMaterial");
            }

            if (deletingIndex > -1)
            {
                component.m_Materials.erase(component.m_Materials.begin() + deletingIndex);
            }

            ImGui::PopID();
        }
    }

    void ComponentInspectorPanel::RenderRendererComponentPanel(entt::registry& registry, entt::entity selectedEntity)
    {
        if (ImGui::CollapsingHeader("Renderer Component"))
        {
            auto& component = registry.get<RendererComponent>(selectedEntity);
            ImGui::PushID("Renderer Component");

            ImGui::Text("Shading model count: %d", static_cast<int>(component.m_ShadingModels.size()));
            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            ImGui::Separator();

            int deletingIndex = -1;
            for (size_t i = 0; i < component.m_ShadingModels.size(); ++i)
            {
                ImGui::PushID(static_cast<int>(i));

                std::string name;
                GetShadingModelName(component.m_ShadingModels[i], name);
                ImGui::Text("Mesh %d: %s", static_cast<int>(i), name.c_str());

                ImGui::SameLine();
                RenderContextMenuButton("Select shading model..", "ShadingModelSelectionPopup");
                RenderShadingModelSelectionContextMenu(component.m_ShadingModels[i]);

                ImGui::SameLine();
                if (ImGui::SmallButton("Remove"))
                {
                    deletingIndex = static_cast<int>(i);
                }

                ImGui::PopID();
            }

            ImGui::Separator();
            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            if (ImGui::Button("Add shading model"))
            {
                component.m_ShadingModels.push_back(ShadingModel::None);
            }

            if (deletingIndex > -1)
            {
                component.m_ShadingModels.erase(component.m_ShadingModels.begin() + deletingIndex);
            }

            ImGui::PopID();
        }
    }

    void ComponentInspectorPanel::RenderComponentPanels(entt::registry& registry, entt::entity selectedEntity)
    {
        RenderIdentifierComponentPanel(registry, selectedEntity);
        RenderHierarchyComponentPanel(registry, selectedEntity);
        RenderTransformComponentPanel(registry, selectedEntity);

        if (registry.all_of<MeshComponent>(selectedEntity))
        {
            RenderMeshComponentPanel(registry, selectedEntity);
        }

        if (registry.all_of<MaterialComponent>(selectedEntity))
        {
            RenderMaterialComponentPanel(registry, selectedEntity);
        }

        if (registry.all_of<RendererComponent>(selectedEntity))
        {
            RenderRendererComponentPanel(registry, selectedEntity);
        }
    }

    void ComponentInspectorPanel::RenderWindowContextMenu(entt::registry& registry, entt::entity selectedEntity)
    {
        if (ImGui::BeginPopupContextWindow())
        {
            RenderAddComponentMenu(registry, selectedEntity);
            RenderRemoveComponentMenu(registry, selectedEntity);

            ImGui::EndPopup();
        }
    }

    void ComponentInspectorPanel::RenderAddComponentMenu(entt::registry& registry, entt::entity selectedEntity)
    {
        if (ImGui::BeginMenu("Add"))
        {
            AddComponentMenuItem<MeshComponent>("Mesh Component", registry, selectedEntity);
            AddComponentMenuItem<MaterialComponent>("Material Component", registry, selectedEntity);
            AddComponentMenuItem<RendererComponent>("Renderer Component", registry, selectedEntity);

            ImGui::EndMenu();
        }
    }

    void ComponentInspectorPanel::RenderRemoveComponentMenu(entt::registry& registry, entt::entity selectedEntity)
    {
        if (ImGui::BeginMenu("Remove"))
        {
            RemoveComponentMenuItem<MaterialComponent>("Material Component", registry, selectedEntity);
            RemoveComponentMenuItem<MeshComponent>("Mesh Component", registry, selectedEntity);
            RemoveComponentMenuItem<RendererComponent>("Renderer Component", registry, selectedEntity);

            ImGui::EndMenu();
        }
    }

}  // namespace gce
