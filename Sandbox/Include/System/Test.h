#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

namespace sandbox
{
    class Test : public gce::ISystem
    {
        public:
            Test(gce::Services& services);
            ~Test() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            gce::SceneSystemService& m_SceneSystemService;
    };
}  // namespace sandbox