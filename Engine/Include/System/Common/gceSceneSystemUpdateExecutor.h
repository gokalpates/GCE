#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class SceneSystemUpdateExecutor : public ISystem
    {
        public:
            SceneSystemUpdateExecutor(Services& services);

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void RunSceneSystemUpdate();

            SceneService& m_SceneService;
            SystemService& m_SystemService;
            SimulationStateService& m_SimulationStateService;
    };
}  // namespace gce