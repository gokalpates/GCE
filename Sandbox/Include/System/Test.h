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
            void CreateEntities();
            void DrawGUI();

            gce::PathService& m_PathService;
            gce::SceneService& m_SceneService;
            gce::DialogService& m_DialogService;
    };
}  // namespace sandbox