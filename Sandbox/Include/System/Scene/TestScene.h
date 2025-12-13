#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

namespace sandbox
{
    class TestScene : public gce::ISystem
    {
        public:
            TestScene(gce::Services& services);
            ~TestScene() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            gce::LoggerService& m_LoggerService;
    };
}  // namespace sandbox