#include "System/Editor/gceHierarchyPanel.h"

#include <imgui.h>

#include "Scene/gceSceneUtilities.h"
#include "GUI/gceGUIUtilities.h"
#include "Scene/Component/gceIdentifierComponent.h"
#include "Scene/Component/gceEditorSelectedEntityTag.h"
#include "Scene/Component/gceHierarchyComponent.h"

namespace gce
{
    HierarchyPanel::HierarchyPanel(Services& services)
        : m_SceneService(services.GetSceneService()),
          m_DebugDrawService(services.GetDebugDrawService()),
          m_DeletedEntity(entt::null),
          m_IsRenamingEntity(false),
          m_IsRenamingScene(false)
    {
    }

    HierarchyPanel::~HierarchyPanel()
    {
    }

    void HierarchyPanel::Initialize()
    {
    }

    void HierarchyPanel::Update()
    {
        auto& activeScene = m_SceneService.GetActiveScene();

        if (ImGui::Begin("Hierarchy Panel"))
        {
            auto& registry = activeScene.GetRegistry();
            auto view = registry.view<HierarchyComponent>();

            RenderWindowContextMenu(activeScene, registry);

            ImGui::Text("Scene: %s", activeScene.GetName().c_str());

            RenderSceneContextMenu();

            ImGui::Separator();

            if (view.empty())
            {
                ImGui::Text("No entities found.");
            }
            else
            {
                for (auto entity : view)
                {
                    auto& hierarchyComponent = view.get<HierarchyComponent>(entity);

                    constexpr int32_t kRootLevelEntity = 0;
                    if (hierarchyComponent.m_DepthLevel == kRootLevelEntity)
                    {
                        RenderEntityTreeNodeRecursive(activeScene, registry, entity);
                    }
                }

                if (m_DeletedEntity != entt::null)
                {
                    activeScene.DestroyEntity(m_DeletedEntity);
                    m_DeletedEntity = entt::null;
                }
            }
        }
        ImGui::End();
    }

    void HierarchyPanel::Shutdown()
    {
    }

    void HierarchyPanel::RenderEntityTreeNodeRecursive(Scene& scene, entt::registry& registry, entt::entity entity)
    {
        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_SpanFullWidth;

        auto children = scene.GetFirstDegreeChildren(entity);
        if (children.empty())
        {
            flags |= ImGuiTreeNodeFlags_Leaf;
        }

        auto selectedEntity = scene::utils::GetEditorSelectedEntity(registry);
        bool currentEntitySelected = (entity == selectedEntity);
        if (currentEntitySelected)
        {
            flags |= ImGuiTreeNodeFlags_Selected;
        }

        ImGui::PushID((void*)(uintptr_t)entity);

        const auto& identifierComponent = registry.get<IdentifierComponent>(entity);
        bool nodeOpen = ImGui::TreeNodeEx(identifierComponent.m_Name.c_str(), flags);

        if (ImGui::IsItemClicked())
        {
            scene::utils::RemoveAllEditorSelections(registry);
            registry.emplace<EditorSelectedEntityTag>(entity);
        }

        RenderEntityDragAndDropTarget(scene, entity);
        RenderEntityContextMenu(scene, registry, entity, currentEntitySelected);

        if (nodeOpen)
        {
            for (auto& child : children)
            {
                RenderEntityTreeNodeRecursive(scene, registry, child);
            }

            ImGui::TreePop();
        }

        ImGui::PopID();
    }

    void HierarchyPanel::RenderEntityContextMenu(Scene& scene,
                                                 entt::registry& registry,
                                                 entt::entity entity,
                                                 bool isCurrentEntitySelected)
    {
        if (ImGui::BeginPopupContextItem())
        {
            if (ImGui::Selectable("Add"))
            {
                auto child = scene.CreateEntity("Child");
                scene.SetParentEntity(child, entity);
            }

            if (ImGui::Selectable("Rename"))
            {
                m_RenamingBuffer = registry.get<IdentifierComponent>(entity).m_Name;
                m_IsRenamingEntity = true;
            }

            if (ImGui::Selectable("Destroy"))
            {
                m_DeletedEntity = entity;
            }

            if (ImGui::Selectable("Duplicate"))
            {
                auto duplicate = scene.DuplicateEntity(entity);

                scene::utils::RemoveAllEditorSelections(registry);
                registry.emplace<EditorSelectedEntityTag>(duplicate);
            }

            ImGui::EndPopup();
        }

        if (isCurrentEntitySelected && m_IsRenamingEntity)
        {
            ImGui::OpenPopup("EntityRenamePopup");
            m_IsRenamingEntity = false;
        }

        if (ImGui::BeginPopup("EntityRenamePopup"))
        {
            ImGui::SetKeyboardFocusHere();

            ImGui::PushID("Rename");
            gui::utils::InputText("", m_RenamingBuffer);
            ImGui::PopID();

            if (ImGui::IsItemActivated())
            {
                m_DebugDrawService.SetInputEnabled(false);
            }
            if (ImGui::IsItemDeactivated())
            {
                m_DebugDrawService.SetInputEnabled(true);
            }

            if (ImGui::IsItemDeactivatedAfterEdit())
            {
                registry.get<IdentifierComponent>(entity).m_Name = m_RenamingBuffer;
                ImGui::CloseCurrentPopup();
            }

            ImGui::EndPopup();
        }
    }

    void HierarchyPanel::RenderEntityDragAndDropTarget(Scene& scene, entt::entity entity)
    {
        if (ImGui::BeginDragDropSource())
        {
            ImGui::SetDragDropPayload("EntityPayload", &entity, sizeof(entt::entity));
            ImGui::Text("Reparent to..");
            ImGui::EndDragDropSource();
        }

        if (ImGui::BeginDragDropTarget())
        {
            const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("EntityPayload");
            if (payload != nullptr)
            {
                scene.SetParentEntity(*reinterpret_cast<entt::entity*>(payload->Data), entity);
            }

            ImGui::EndDragDropTarget();
        }
    }

    void HierarchyPanel::RenderWindowContextMenu(Scene& scene, entt::registry& registry)
    {
        if (ImGui::BeginPopupContextWindow())
        {
            if (ImGui::Selectable("Add"))
            {
                auto entity = scene.CreateEntity("Entity");

                scene::utils::RemoveAllEditorSelections(registry);
                registry.emplace<EditorSelectedEntityTag>(entity);
            }

            ImGui::EndPopup();
        }
    }

    void HierarchyPanel::RenderSceneContextMenu()
    {
        if (ImGui::BeginPopupContextItem("SceneContextMenu"))
        {
            if (ImGui::Selectable("Rename"))
            {
                m_RenamingBuffer.clear();
                m_IsRenamingScene = true;
            }

            ImGui::EndPopup();
        }

        if (m_IsRenamingScene)
        {
            ImGui::OpenPopup("SceneRenamePopup");
            m_IsRenamingScene = false;
        }

        if (ImGui::BeginPopup("SceneRenamePopup"))
        {
            ImGui::SetKeyboardFocusHere();

            ImGui::PushID("Rename");
            gui::utils::InputText("", m_RenamingBuffer);
            ImGui::PopID();

            if (ImGui::IsItemActivated())
            {
                m_DebugDrawService.SetInputEnabled(false);
            }
            if (ImGui::IsItemDeactivated())
            {
                m_DebugDrawService.SetInputEnabled(true);
            }

            if (ImGui::IsItemDeactivatedAfterEdit())
            {
                m_SceneService.GetActiveScene().SetName(m_RenamingBuffer);
                ImGui::CloseCurrentPopup();
            }

            ImGui::EndPopup();
        }
    }
}  // namespace gce
