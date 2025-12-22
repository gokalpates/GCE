#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

namespace sandbox
{
    class MainSystem : public gce::ISystem
    {
        public:
            MainSystem(gce::Services& services);
            ~MainSystem() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            gce::Services& m_Services;
            gce::SystemService& m_SystemService;
            gce::CameraService& m_CameraService;
    };
}  // namespace sandbox