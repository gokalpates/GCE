#include "Core/gceServices.h"

namespace gce
{
    Services::Services(const ServiceConfiguration& configuration)
        : m_Configuration(configuration),
          m_PathService(configuration),
          m_EventService(m_LoggerService),
          m_WindowService(configuration, m_LoggerService),
          m_InputService(m_WindowService),
          m_GraphicsService(m_LoggerService, m_EventService, m_WindowService),
          m_ShaderService(m_LoggerService),
          m_ResourceManagerService(m_LoggerService, m_GraphicsService, m_PathService),
          m_GUIService(m_LoggerService, m_EventService, m_WindowService, m_GraphicsService),
          m_SceneService(m_PathService, m_LoggerService),
          m_DebugDrawService(m_GraphicsService,
                             m_ShaderService,
                             m_StatisticsService,
                             m_WindowService,
                             m_CameraService,
                             m_InputService,
                             m_ResourceManagerService,
                             m_PathService),
          m_AssetImporterService(m_LoggerService, m_ResourceManagerService, m_SceneService, m_GraphicsService, m_PathService),
          m_SystemService(m_LoggerService, m_SimulationStateService)
    {
    }

    void Services::Initialize()
    {
        m_LoggerService.Initialize();
        m_EventService.Initialize();
        m_WindowService.Initialize();
        m_InputService.Initialize();
        m_GraphicsService.Initialize();
        m_ShaderService.Initialize();
        m_GUIService.Initialize();
        m_SceneService.Initialize();
    }

    void Services::Shutdown()
    {
        m_SceneService.Shutdown();
        m_GUIService.Shutdown();
        m_ResourceManagerService.Shutdown();
        m_ShaderService.Shutdown();
        m_GraphicsService.Shutdown();
        m_WindowService.Shutdown();
        m_EventService.Shutdown();
    }

    const ServiceConfiguration& Services::GetConfiguration() const
    {
        return m_Configuration;
    }

    PathService& Services::GetPathService()
    {
        return m_PathService;
    }

    StateService& Services::GetStateService()
    {
        return m_StateService;
    }

    LoggerService& Services::GetLoggerService()
    {
        return m_LoggerService;
    }

    EventService& Services::GetEventService()
    {
        return m_EventService;
    }

    WindowService& Services::GetWindowService()
    {
        return m_WindowService;
    }

    InputService& Services::GetInputService()
    {
        return m_InputService;
    }

    GraphicsService& Services::GetGraphicsService()
    {
        return m_GraphicsService;
    }

    ShaderService& Services::GetShaderService()
    {
        return m_ShaderService;
    }

    ResourceManagerService& Services::GetResourceManagerService()
    {
        return m_ResourceManagerService;
    }

    GUIService& Services::GetGUIService()
    {
        return m_GUIService;
    }

    StatisticsService& Services::GetStatisticsService()
    {
        return m_StatisticsService;
    }

    SceneService& Services::GetSceneService()
    {
        return m_SceneService;
    }

    CameraService& Services::GetCameraService()
    {
        return m_CameraService;
    }

    DebugDrawService& Services::GetDebugDrawService()
    {
        return m_DebugDrawService;
    }

    AssetImporterService& Services::GetAssetImporterService()
    {
        return m_AssetImporterService;
    }

    DialogService& Services::GetDialogService()
    {
        return m_DialogService;
    }

    SimulationStateService& Services::GetSimulationStateService()
    {
        return m_SimulationStateService;
    }

    SystemService& Services::GetSystemService()
    {
        return m_SystemService;
    }

}  // namespace gce