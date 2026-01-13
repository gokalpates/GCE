#pragma once

#include "Core/gceICamera.h"

namespace gce
{
    class CameraService
    {
        public:
            CameraService();

            void SetActiveCamera(ICamera* camera);
            ICamera* GetActiveCamera() const;

        private:
            ICamera* m_ActiveCamera;
    };
}  // namespace gce