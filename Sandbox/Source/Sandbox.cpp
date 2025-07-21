#include <Core/gceEntryPoint.h>

#include <Rendering/gceDefaultRenderer.h>

#include "System/Test.h"

namespace sandbox
{
    class Sandbox : public gce::Application
    {
        public:
            Sandbox(gce::Services& services) : gce::Application(services)
            {
                SetRenderer(std::make_unique<gce::DefaultRenderer>(services));
                SetBaseResourcePath(std::filesystem::current_path() / "../../../../Sandbox");

                AddSystem(std::make_unique<Test>(services));
            }

            ~Sandbox() override
            {
            }
    };
}  // namespace sandbox

std::unique_ptr<gce::Application> CreateClientApplication(gce::Services& services)
{
    return std::make_unique<sandbox::Sandbox>(services);
}
