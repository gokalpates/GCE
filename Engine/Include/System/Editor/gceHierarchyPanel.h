#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class HierarchyPanel : public ISystem
    {
        public:
            explicit HierarchyPanel(Services& services);
            ~HierarchyPanel() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void RenderEntityTreeNodeRecursive(Scene& scene, entt::registry& registry, entt::entity entity);
            void RenderEntityContextMenu(Scene& scene,
                                         entt::registry& registry,
                                         entt::entity entity,
                                         bool isCurrentEntitySelected);
            void RenderEntityDragAndDropTarget(Scene& scene, entt::entity entity);
            void RenderWindowContextMenu(Scene& scene, entt::registry& registry);
            void RenderSceneContextMenu();

            SceneService& m_SceneService;
            DebugDrawService& m_DebugDrawService;

            entt::entity m_DeletedEntity;
            bool m_IsRenamingEntity;
            bool m_IsRenamingScene;
            std::string m_RenamingBuffer;
    };
}  // namespace gce