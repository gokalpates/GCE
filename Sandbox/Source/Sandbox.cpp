#include <Core/gceEntryPoint.h>

#include <System/Editor/gceEditorHierarchyPanel.h>
#include <System/Editor/gceEditorComponentInspectorPanel.h>
#include <System/Editor/gceEditorCameraSystem.h>
#include <System/Editor/gceEditorStatisticsPanel.h>
#include <System/Editor/gceEditorGizmo.h>
#include <System/Editor/gceEditorMainMenuBar.h>
#include <System/Editor/gceEditorDockSpace.h>
#include <System/Editor/gceEditorMousePicking.h>
#include <System/Common/gceTransformSystem.h>
#include <System/Common/gceDefaultResourceLoaderSystem.h>
#include <System/Common/gceSimulationControllerSystem.h>
#include <System/Common/gceViewRelativeTransformSystem.h>
#include <System/Common/gceSimulationExitSystem.h>
#include <System/Rendering/gceDefaultRenderSystem.h>

#include "System/MainSystem.h"

namespace sandbox
{
    class Sandbox : public gce::Application
    {
        public:
            Sandbox(gce::Services& services) : gce::Application(services), m_Services(services)
            {
            }

            ~Sandbox() override
            {
            }

            void ComposeApplication() override
            {
                constexpr auto runInIdle = gce::SimulationState::Idle;
                constexpr auto runInRunning = gce::SimulationState::Running;
                constexpr auto runInBoth = gce::SimulationState::Idle | gce::SimulationState::Running;

                AddApplicationSystem(std::make_unique<gce::DefaultResourceLoaderSystem>(m_Services), runInBoth);
                AddApplicationSystem(std::make_unique<gce::SimulationControllerSystem>(m_Services), runInBoth);

                AddApplicationSystem(std::make_unique<gce::EditorDockSpace>(), runInIdle);
                AddApplicationSystem(std::make_unique<gce::EditorMainMenuBar>(m_Services), runInIdle);
                AddApplicationSystem(std::make_unique<gce::EditorCameraSystem>(m_Services), runInIdle);
                AddApplicationSystem(std::make_unique<gce::EditorHierarchyPanel>(m_Services), runInIdle);
                AddApplicationSystem(std::make_unique<gce::EditorComponentInspectorPanel>(m_Services), runInIdle);
                AddApplicationSystem(std::make_unique<gce::EditorMousePicking>(m_Services), runInIdle);
                AddApplicationSystem(std::make_unique<gce::EditorGizmo>(m_Services), runInIdle);
                AddApplicationSystem(std::make_unique<gce::EditorStatisticsPanel>(m_Services), runInIdle);

                AddApplicationSystem(std::make_unique<MainSystem>(m_Services), runInBoth);

                AddApplicationSystem(std::make_unique<gce::TransformSystem>(m_Services), runInBoth);
                AddApplicationSystem(std::make_unique<gce::ViewRelativeTransformSystem>(m_Services), runInBoth);
                AddApplicationSystem(std::make_unique<gce::SimulationExitSystem>(m_Services), runInRunning);

                SetRenderSystem(std::make_unique<gce::DefaultRenderSystem>(m_Services));
            }

        private:
            gce::Services& m_Services;
    };
}  // namespace sandbox

void ConfigureCoreServices(gce::ServiceConfiguration& configuration)
{
    configuration.m_WindowTitle = "Sandbox";
    configuration.m_ProjectDirectory =
        std::filesystem::weakly_canonical(std::filesystem::current_path() / "../../../../Sandbox");
}

std::unique_ptr<gce::Application> CreateClientApplication(gce::Services& services)
{
    return std::make_unique<sandbox::Sandbox>(services);
}
