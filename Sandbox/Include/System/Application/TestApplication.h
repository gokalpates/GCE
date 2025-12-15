#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

namespace sandbox
{
    class TestApplication : public gce::ISystem
    {
        public:
            TestApplication(gce::Services& services);
            ~TestApplication() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            gce::Services& m_Services;
            gce::SceneSystemService& m_SceneSystemService;
    };
}  // namespace sandbox