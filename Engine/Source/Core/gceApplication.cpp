#include "Core/gceApplication.h"

#include "System/Rendering/gceDefaultRenderSystem.h"
#include "System/Editor/gceEditorHierarchyPanel.h"
#include "System/Editor/gceEditorComponentInspectorPanel.h"
#include "System/Editor/gceEditorCameraSystem.h"
#include "System/Editor/gceEditorStatisticsPanel.h"
#include "System/Editor/gceEditorGizmo.h"
#include "System/Editor/gceEditorMainMenuBar.h"
#include "System/Editor/gceEditorDockSpace.h"
#include "System/Editor/gceEditorMousePicking.h"
#include "System/Common/gceTransformSystem.h"
#include "System/Common/gceDefaultResourceLoaderSystem.h"
#include "System/Common/gceSimulationControllerSystem.h"
#include "System/Common/gceViewRelativeTransformSystem.h"
#include "System/Common/gceSimulationExitSystem.h"

namespace gce
{
    Application::Application(Services& services)
        : m_Services(services),
          m_StateService(services.GetStateService()),
          m_EventService(services.GetEventService()),
          m_ShaderService(services.GetShaderService()),
          m_StatisticsService(services.GetStatisticsService()),
          m_GUIService(services.GetGUIService()),
          m_DebugDrawService(services.GetDebugDrawService()),
          m_SystemService(services.GetSystemService()),
          m_SimulationStateService(services.GetSimulationStateService()),
          m_IsRunning(true)
    {
        m_EventService.AddEventListener(
            [this](const SDL_Event* event)
            {
                switch (event->type)
                {
                    case SDL_EVENT_QUIT:
                    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                        m_IsRunning = false;
                        break;
                    default:
                        break;
                }
            });
    }

    void Application::Run()
    {
        ComposeApplication();

        m_SystemService.InitializeRenderSystem();
        m_ShaderService.EndCompilingSession();

        m_SystemService.InitializeApplicationSystems();

        while (m_IsRunning)
        {
            m_StatisticsService.BeginFrame();

            m_StateService.Commit();
            m_EventService.PollEvents();
            m_GUIService.BeginFrame();
            m_DebugDrawService.BeginFrame();
            m_SimulationStateService.Commit();

            m_SystemService.UpdateApplicationSystems();

            m_DebugDrawService.EndFrame();
            m_GUIService.EndFrame();

            m_SystemService.UpdateRenderSystem();

            m_StatisticsService.EndFrame();
        }

        m_SystemService.ShutdownApplicationSystems();

        m_SystemService.ShutdownRenderSystem();
    }

    void Application::ComposeApplication()
    {
        constexpr auto runInIdle = SimulationState::Idle;
        constexpr auto runInRunning = SimulationState::Running;
        constexpr auto runInBoth = SimulationState::Idle | SimulationState::Running;

        AddApplicationSystem(std::make_unique<DefaultResourceLoaderSystem>(m_Services), runInBoth);
        AddApplicationSystem(std::make_unique<SimulationControllerSystem>(m_Services), runInBoth);

        AddApplicationSystem(std::make_unique<EditorDockSpace>(), runInIdle);
        AddApplicationSystem(std::make_unique<EditorMainMenuBar>(m_Services), runInIdle);
        AddApplicationSystem(std::make_unique<EditorCameraSystem>(m_Services), runInIdle);
        AddApplicationSystem(std::make_unique<EditorHierarchyPanel>(m_Services), runInIdle);
        AddApplicationSystem(std::make_unique<EditorComponentInspectorPanel>(m_Services), runInIdle);
        AddApplicationSystem(std::make_unique<EditorMousePicking>(m_Services), runInIdle);
        AddApplicationSystem(std::make_unique<EditorGizmo>(m_Services), runInIdle);
        AddApplicationSystem(std::make_unique<EditorStatisticsPanel>(m_Services), runInIdle);

        AddApplicationSystem(std::make_unique<TransformSystem>(m_Services), runInBoth);
        AddApplicationSystem(std::make_unique<ViewRelativeTransformSystem>(m_Services), runInBoth);
        AddApplicationSystem(std::make_unique<SimulationExitSystem>(m_Services), runInRunning);

        SetRenderSystem(std::make_unique<DefaultRenderSystem>(m_Services));
    }

    void Application::AddApplicationSystem(std::unique_ptr<ISystem> system, SimulationState executionStates)
    {
        m_SystemService.AddApplicationSystem(std::move(system), executionStates);
    }

    void Application::SetRenderSystem(std::unique_ptr<ISystem> system)
    {
        m_SystemService.SetRenderSystem(std::move(system));
    }
}  // namespace gce