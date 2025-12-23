#include "Core/gceCameraService.h"

namespace gce
{
    CameraService::CameraService()
        : m_ViewMatrix(1.0), m_ProjectionMatrix(1.0), m_CameraFovInDegrees(0.0), m_CameraPosition(0.0), m_CameraDirection(0.0)
    {
    }

    void CameraService::SetCameraFovInDegrees(double fovInDegrees)
    {
        m_CameraFovInDegrees = fovInDegrees;
    }

    double CameraService::GetCameraFovInDegrees() const
    {
        return m_CameraFovInDegrees;
    }

    void CameraService::SetCameraPosition(const glm::dvec3& cameraPosition)
    {
        m_CameraPosition = cameraPosition;
    }

    const glm::dvec3& CameraService::GetCameraPosition() const
    {
        return m_CameraPosition;
    }

    void CameraService::SetCameraDirection(const glm::dvec3& cameraDirection)
    {
        m_CameraDirection = cameraDirection;
    }

    const glm::dvec3& CameraService::GetCameraDirection() const
    {
        return m_CameraDirection;
    }

    void CameraService::SetViewMatrix(const glm::dmat4& view)
    {
        m_ViewMatrix = view;
    }

    const glm::dmat4& CameraService::GetViewMatrix() const
    {
        return m_ViewMatrix;
    }

    glm::dmat4 CameraService::GetRotationOnlyViewMatrix() const
    {
        glm::dmat4 rotationOnlyView = m_ViewMatrix;
        rotationOnlyView[3] = glm::dvec4(0.0, 0.0, 0.0, 1.0);

        return rotationOnlyView;
    }

    void CameraService::SetProjectionMatrix(const glm::dmat4& projection)
    {
        m_ProjectionMatrix = projection;
    }

    const glm::dmat4& CameraService::GetProjectionMatrix() const
    {
        return m_ProjectionMatrix;
    }
}  // namespace gce