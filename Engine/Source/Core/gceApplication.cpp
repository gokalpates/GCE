#include "Core/gceApplication.h"

#include "Rendering/gceNullRenderer.h"
#include "System/Editor/gceDemoWindow.h"
#include "System/Editor/gceHierarchyPanel.h"
#include "System/Editor/gceComponentInspectorPanel.h"
#include "System/Editor/gceEditorCamera.h"
#include "System/Editor/gceStatisticsPanel.h"
#include "System/Editor/gceEditorGizmo.h"
#include "System/Editor/gceMainMenuBar.h"
#include "System/Editor/gceDockSpace.h"
#include "System/Common/gceTransformSystem.h"
#include "System/Common/gceDefaultResource.h"
#include "System/Common/gceMousePicking.h"
#include "System/Common/gceSimulationOrchestrator.h"
#include "System/Common/gceSceneSystemUpdateExecutor.h"

namespace gce
{
    Application::Application(Services& services)
        : m_Services(services),
          m_StateService(services.GetStateService()),
          m_WindowService(services.GetWindowService()),
          m_ShaderService(services.GetShaderService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_StatisticsService(services.GetStatisticsService()),
          m_InputService(services.GetInputService()),
          m_GUIService(services.GetGUIService()),
          m_DebugDrawService(services.GetDebugDrawService()),
          m_SceneService(services.GetSceneService()),
          m_AssetImporterService(services.GetAssetImporterService()),
          m_SystemService(services.GetSystemService()),
          m_SimulationStateService(services.GetSimulationStateService()),
          m_Renderer(std::make_unique<NullRenderer>())
    {
        AddSystem(std::make_unique<DefaultResource>(services));
        AddSystem(std::make_unique<SimulationOrchestrator>(services));
        AddSystem(std::make_unique<DockSpace>(services));
        AddSystem(std::make_unique<MainMenuBar>(services));
        AddSystem(std::make_unique<EditorCamera>(services));
        AddSystem(std::make_unique<HierarchyPanel>(services));
        AddSystem(std::make_unique<ComponentInspectorPanel>(services));
        AddSystem(std::make_unique<MousePicking>(services));
        AddSystem(std::make_unique<EditorGizmo>(services));
        AddSystem(std::make_unique<StatisticsPanel>(services));
        // AddSystem(std::make_unique<DemoWindow>());
        AddSystem(std::make_unique<SceneSystemUpdateExecutor>(services));
        AddSystem(std::make_unique<TransformSystem>(services));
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

        while (!m_WindowService.WindowShouldClose())
        {
            m_StatisticsService.BeginFrame();

            m_StateService.Commit();
            m_InputService.PollEvents();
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
}  // namespace gce