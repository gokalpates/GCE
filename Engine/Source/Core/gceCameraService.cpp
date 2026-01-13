#include "Core/gceCameraService.h"

namespace gce
{
    CameraService::CameraService() : m_ActiveCamera(nullptr)
    {
    }

    void CameraService::SetActiveCamera(ICamera* camera)
    {
        m_ActiveCamera = camera;
    }

    ICamera* CameraService::GetActiveCamera() const
    {
        return m_ActiveCamera;
    }
}  // namespace gce