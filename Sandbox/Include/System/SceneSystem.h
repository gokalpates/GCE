#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

namespace sandbox
{
    class SceneSystem : public gce::ISystem
    {
        public:
            SceneSystem(gce::Services& services);

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            gce::LoggerService& m_LoggerService;
    };
}  // namespace sandbox