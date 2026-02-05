#include <Core/gceEntryPoint.h>

#include <Rendering/gceDefaultRenderer.h>

#include "System/MainSystem.h"

namespace sandbox
{
    class Sandbox : public gce::Application
    {
        public:
            Sandbox(gce::Services& services) : gce::Application(services)
            {
                SetRenderer(std::make_unique<gce::DefaultRenderer>(services));
            }

            ~Sandbox() override
            {
            }

        protected:
            void RegisterClientSystems(gce::Services& services) override
            {
                constexpr auto runInBoth = gce::SimulationState::Idle | gce::SimulationState::Running;
                AddSystem(std::make_unique<MainSystem>(services), runInBoth);
            }
    };
}  // namespace sandbox

std::unique_ptr<gce::Application> CreateClientApplication(gce::Services& services)
{
    return std::make_unique<sandbox::Sandbox>(services);
}
