#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

namespace sandbox
{
    class SecondSceneSystem : public gce::ISystem
    {
        public:
            SecondSceneSystem(gce::Services& services);

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            gce::LoggerService& m_LoggerService;
    };
}  // namespace sandbox