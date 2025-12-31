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
            StatisticsService& m_StatisticsService;
            GUIService& m_GUIService;
            DebugDrawService& m_DebugDrawService;
            SystemService& m_SystemService;
            SimulationStateService& m_SimulationStateService;

            std::unique_ptr<IRenderer> m_Renderer;
    };
}  // namespace gce

std::unique_ptr<gce::Application> CreateClientApplication(gce::Services& services);