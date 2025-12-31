#include "Core/gceApplication.h"

#include "Rendering/gceNullRenderer.h"
#include "System/Editor/gceEditorDemoWindow.h"
#include "System/Editor/gceEditorHierarchyPanel.h"
#include "System/Editor/gceEditorComponentInspectorPanel.h"
#include "System/Editor/gceEditorCamera.h"
#include "System/Editor/gceEditorStatisticsPanel.h"
#include "System/Editor/gceEditorGizmo.h"
#include "System/Editor/gceEditorMainMenuBar.h"
#include "System/Editor/gceEditorDockSpace.h"
#include "System/Editor/gceEditorMousePicking.h"
#include "System/Editor/gceEditorStateInspectorPanel.h"
#include "System/Common/gceTransformSystem.h"
#include "System/Common/gceDefaultResourceLoaderSystem.h"
#include "System/Common/gceSimulationControllerSystem.h"
#include "System/Common/gceViewRelativeTransformSystem.h"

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
          m_IsRunning(true),
          m_Renderer(std::make_unique<NullRenderer>())
    {
        AddSystem(std::make_unique<DefaultResourceLoaderSystem>(services));
        AddSystem(std::make_unique<SimulationControllerSystem>(services));

        AddSystem(std::make_unique<EditorDockSpace>(services));
        AddSystem(std::make_unique<EditorMainMenuBar>(services));
        AddSystem(std::make_unique<EditorCamera>(services));
        AddSystem(std::make_unique<EditorHierarchyPanel>(services));
        AddSystem(std::make_unique<EditorComponentInspectorPanel>(services));
        AddSystem(std::make_unique<EditorMousePicking>(services));
        AddSystem(std::make_unique<EditorGizmo>(services));
        AddSystem(std::make_unique<EditorStatisticsPanel>(services));
        // AddSystem(std::make_unique<EditorStateInspectorPanel>(services));
        // AddSystem(std::make_unique<EditorDemoWindow>());

        AddSystem(std::make_unique<TransformSystem>(services));
        AddSystem(std::make_unique<ViewRelativeTransformSystem>(services));

        AddEventListener();
    }

    void Application::AddSystem(std::unique_ptr<ISystem> system)
    {
        m_SystemService.AddApplicationSystem(std::move(system));
    }

    void Application::SetRenderer(std::unique_ptr<IRenderer> renderer)
    {
        m_Renderer = std::move(renderer);
    }

    void Application::Run()
    {
        m_Renderer->Initialize();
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

            m_Renderer->Render();

            m_StatisticsService.EndFrame();
        }

        m_SystemService.ShutdownApplicationSystems();

        m_Renderer->Shutdown();
    }

    void Application::AddEventListener()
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
}  // namespace gce