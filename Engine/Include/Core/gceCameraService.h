#pragma once

#include "Core/gceICamera.h"

namespace gce
{
    class CameraService
    {
        public:
            CameraService();

            void SetActiveCamera(ICamera* camera);
            ICamera* GetActiveCamera();

        private:
            ICamera* m_ActiveCamera;
    };
}  // namespace gce