#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

#include "Scene/Component/gceMeshComponent.h"
#include "Scene/Component/gceMaterialComponent.h"

namespace gce
{
    class ComponentInspectorPanel : public ISystem
    {
        public:
            explicit ComponentInspectorPanel(Services& services);
            ~ComponentInspectorPanel() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void RenderIdentifierComponentPanel(entt::registry& registry, entt::entity selectedEntity);
            void RenderHierarchyComponentPanel(entt::registry& registry, entt::entity selectedEntity);
            void RenderTransformComponentPanel(entt::registry& registry, entt::entity selectedEntity);
            void RenderMeshComponentPanel(entt::registry& registry, entt::entity selectedEntity);
            void RenderMaterialComponentPanel(entt::registry& registry, entt::entity selectedEntity);
            void RenderRendererComponentPanel(entt::registry& registry, entt::entity selectedEntity);
            void RenderComponentPanels(entt::registry& registry, entt::entity selectedEntity);
            void RenderWindowContextMenu(entt::registry& registry, entt::entity selectedEntity);
            void RenderAddComponentMenu(entt::registry& registry, entt::entity selectedEntity);
            void RenderRemoveComponentMenu(entt::registry& registry, entt::entity selectedEntity);

            SceneService& m_SceneService;
            ResourceManagerService& m_ResourceManagerService;
            DebugDrawService& m_DebugDrawService;
    };
}  // namespace gce
