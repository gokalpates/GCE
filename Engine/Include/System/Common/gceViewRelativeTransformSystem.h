#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class ViewRelativeTransformSystem : public ISystem
    {
        public:
            ViewRelativeTransformSystem(Services& services);

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            SceneService& m_SceneService;
            CameraService& m_CameraService;
    };
}  // namespace gce