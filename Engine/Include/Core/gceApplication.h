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

            void Run();

        protected:
            virtual void ComposeApplication();
            void AddApplicationSystem(std::unique_ptr<ISystem> system, SimulationState executionStates);
            void SetRenderer(std::unique_ptr<IRenderer> renderer);

        private:
            Services& m_Services;

            StateService& m_StateService;
            EventService& m_EventService;
            ShaderService& m_ShaderService;
            StatisticsService& m_StatisticsService;
            GUIService& m_GUIService;
            DebugDrawService& m_DebugDrawService;
            SystemService& m_SystemService;
            SimulationStateService& m_SimulationStateService;

            bool m_IsRunning;
            std::unique_ptr<IRenderer> m_Renderer;
    };
}  // namespace gce

extern void ConfigureCoreServices(gce::ServiceConfiguration& configuration);
extern std::unique_ptr<gce::Application> CreateClientApplication(gce::Services& services);