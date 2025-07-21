#include "Core/gceCameraService.h"

namespace gce
{
    CameraService::CameraService()
        : m_ViewMatrix(1.f), m_ProjectionMatrix(1.f), m_CameraFovInDegrees(0.f), m_CameraPosition(0.f), m_CameraDirection(0.f)
    {
    }

    void CameraService::SetCameraFovInDegrees(float fovInDegrees)
    {
        m_CameraFovInDegrees = fovInDegrees;
    }

    float CameraService::GetCameraFovInDegrees() const
    {
        return m_CameraFovInDegrees;
    }

    void CameraService::SetCameraPosition(const glm::vec3& cameraPosition)
    {
        m_CameraPosition = cameraPosition;
    }

    const glm::vec3& CameraService::GetCameraPosition() const
    {
        return m_CameraPosition;
    }

    void CameraService::SetCameraDirection(const glm::vec3& cameraDirection)
    {
        m_CameraDirection = cameraDirection;
    }

    const glm::vec3& CameraService::GetCameraDirection() const
    {
        return m_CameraDirection;
    }

    void CameraService::SetViewMatrix(const glm::mat4& view)
    {
        m_ViewMatrix = view;
    }

    const glm::mat4& CameraService::GetViewMatrix() const
    {
        return m_ViewMatrix;
    }

    void CameraService::SetProjectionMatrix(const glm::mat4& projection)
    {
        m_ProjectionMatrix = projection;
    }

    const glm::mat4& CameraService::GetProjectionMatrix() const
    {
        return m_ProjectionMatrix;
    }
}  // namespace gce