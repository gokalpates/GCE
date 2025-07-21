#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class Transform : public ISystem
    {
        public:
            Transform(Services& services);
            ~Transform() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            SceneService& m_SceneService;
    };
}  // namespace gce
