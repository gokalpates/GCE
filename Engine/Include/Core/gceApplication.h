#pragma once

#include <memory>

#include "Core/gceServices.h"
#include "Core/gceISystem.h"
#include "Rendering/gceIRenderer.h"

namespace gce
{
    class Application
    {
        public:
            Application(Services& services);
            virtual ~Application() = default;

            void AddSystem(std::unique_ptr<ISystem> system);
            void SetRenderer(std::unique_ptr<IRenderer> renderer);
            void Run();

        private:
            Services& m_Services;

            StateService& m_StateService;
            WindowService& m_WindowService;
            ShaderService& m_ShaderService;
            ResourceManagerService& m_ResourceManagerService;
            StatisticsService& m_StatisticsService;
            InputService& m_InputService;
            GUIService& m_GUIService;
            DebugDrawService& m_DebugDrawService;
            SceneService& m_SceneService;
            AssetImporterService& m_AssetImporterService;
            SystemService& m_SystemService;
            SimulationStateService& m_SimulationStateService;

            std::unique_ptr<IRenderer> m_Renderer;
    };
}  // namespace gce

std::unique_ptr<gce::Application> CreateClientApplication(gce::Services& services);