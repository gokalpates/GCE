#pragma once

#include "Core/gceServiceConfiguration.h"
#include "Core/gcePathService.h"
#include "Core/gceStateService.h"
#include "Core/gceLoggerService.h"
#include "Core/gceWindowService.h"
#include "Core/gceInputService.h"
#include "Graphics/gceGraphicsService.h"
#include "Graphics/gceShaderService.h"
#include "Core/gceResourceManagerService.h"
#include "GUI/gceGUIService.h"
#include "Core/gceStatisticsService.h"
#include "Scene/gceSceneService.h"
#include "Core/gceCameraService.h"
#include "Graphics/gceDebugDrawService.h"
#include "Scene/gceAssetImporterService.h"
#include "Core/gceDialogService.h"
#include "Core/gceSystemService.h"
#include "Core/gceSimulationStateService.h"
#include "Core/gceEventService.h"

namespace gce
{
    class Services
    {
        public:
            Services(const ServiceConfiguration& configuration);

            void Initialize();
            void Shutdown();

            const ServiceConfiguration& GetConfiguration() const;

            PathService& GetPathService();
            StateService& GetStateService();
            LoggerService& GetLoggerService();
            EventService& GetEventService();
            WindowService& GetWindowService();
            InputService& GetInputService();
            GraphicsService& GetGraphicsService();
            ShaderService& GetShaderService();
            ResourceManagerService& GetResourceManagerService();
            GUIService& GetGUIService();
            StatisticsService& GetStatisticsService();
            SceneService& GetSceneService();
            CameraService& GetCameraService();
            DebugDrawService& GetDebugDrawService();
            AssetImporterService& GetAssetImporterService();
            DialogService& GetDialogService();
            SimulationStateService& GetSimulationStateService();
            SystemService& GetSystemService();

        private:
            ServiceConfiguration m_Configuration;

            PathService m_PathService;
            StateService m_StateService;
            LoggerService m_LoggerService;
            EventService m_EventService;
            WindowService m_WindowService;
            InputService m_InputService;
            GraphicsService m_GraphicsService;
            ShaderService m_ShaderService;
            ResourceManagerService m_ResourceManagerService;
            GUIService m_GUIService;
            StatisticsService m_StatisticsService;
            SceneService m_SceneService;
            CameraService m_CameraService;
            DebugDrawService m_DebugDrawService;
            AssetImporterService m_AssetImporterService;
            DialogService m_DialogService;
            SimulationStateService m_SimulationStateService;
            SystemService m_SystemService;
    };
}  // namespace gce
