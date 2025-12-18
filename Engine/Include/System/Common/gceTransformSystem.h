#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class TransformSystem : public ISystem
    {
        public:
            TransformSystem(Services& services);
            ~TransformSystem() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            SceneService& m_SceneService;
    };
}  // namespace gce
