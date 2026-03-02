#include "Feature/Camera/EditorCamera.h"

#include <glm/gtc/matrix_transform.hpp>

namespace gce
{
    EditorCamera::EditorCamera()
        : m_Fov(45.0),
          m_Sensitivity(0.1),
          m_CameraSpeed(1.0),
          m_Near(0.1),
          m_Far(100.0),
          m_CameraPosition(0.0, 0.0, 0.0),
          m_CameraFront(0.0, 0.0, -1.0),
          m_WorldUp(0.0, 1.0, 0.0),
          m_Yaw(-90.0),
          m_Pitch(0.0),
          m_LastX(0.0),
          m_LastY(0.0),
          m_View(1.0),
          m_RotationOnlyView(1.0),
          m_Projection(1.0)
    {
    }

    EditorCamera::~EditorCamera()
    {
    }

    void EditorCamera::SetCameraFov(double fovInDegrees)
    {
        m_Fov = fovInDegrees;
    }

    double EditorCamera::GetCameraFov() const
    {
        return m_Fov;
    }

    void EditorCamera::SetCameraPosition(const glm::dvec3& position)
    {
        m_CameraPosition = position;
    }

    const glm::dvec3& EditorCamera::GetCameraPosition() const
    {
        return m_CameraPosition;
    }

    void EditorCamera::SetCameraDirection(const glm::dvec3& direction)
    {
        m_CameraFront = direction;
    }

    const glm::dvec3& EditorCamera::GetCameraDirection() const
    {
        return m_CameraFront;
    }

    void EditorCamera::SetCameraNear(double nearPlaneInMeters)
    {
        m_Near = nearPlaneInMeters;
    }

    double EditorCamera::GetCameraNear() const
    {
        return m_Near;
    }

    void EditorCamera::SetCameraFar(double farPlaneInMeters)
    {
        m_Far = farPlaneInMeters;
    }

    double EditorCamera::GetCameraFar() const
    {
        return m_Far;
    }

    const glm::dmat4& EditorCamera::GetViewMatrix() const
    {
        return m_View;
    }

    const glm::dmat4& EditorCamera::GetRotationOnlyViewMatrix() const
    {
        return m_RotationOnlyView;
    }

    const glm::dmat4& EditorCamera::GetProjectionMatrix() const
    {
        return m_Projection;
    }

    void EditorCamera::SetCameraSensitivity(double sensitivity)
    {
        m_Sensitivity = sensitivity;
    }

    double EditorCamera::GetCameraSensitivity() const
    {
        return m_Sensitivity;
    }

    void EditorCamera::SetCameraSpeed(double cameraSpeedInMetersPerSeconds)
    {
        m_CameraSpeed = cameraSpeedInMetersPerSeconds;
    }

    double EditorCamera::GetCameraSpeed() const
    {
        return m_CameraSpeed;
    }

    void EditorCamera::HandleKeyboardInputs(InputService& inputService, double deltaTimeInSeconds)
    {
        glm::dvec3 cameraRight = glm::normalize(glm::cross(m_CameraFront, m_WorldUp));

        if (inputService.IsKeyPressed(SDL_SCANCODE_W))
        {
            m_CameraPosition += m_CameraSpeed * m_CameraFront * deltaTimeInSeconds;
        }
        if (inputService.IsKeyPressed(SDL_SCANCODE_S))
        {
            m_CameraPosition -= m_CameraSpeed * m_CameraFront * deltaTimeInSeconds;
        }
        if (inputService.IsKeyPressed(SDL_SCANCODE_D))
        {
            m_CameraPosition += m_CameraSpeed * cameraRight * deltaTimeInSeconds;
        }
        if (inputService.IsKeyPressed(SDL_SCANCODE_A))
        {
            m_CameraPosition -= m_CameraSpeed * cameraRight * deltaTimeInSeconds;
        }
    }

    void EditorCamera::HandleMouseInputs(InputService& inputService)
    {
        glm::vec2 mouseDelta = inputService.GetMouseDelta();

        constexpr double deadZone = 0.001;
        if (glm::abs(mouseDelta.x) < deadZone && glm::abs(mouseDelta.y) < deadZone)
        {
            return;
        }

        double xOffset = mouseDelta.x * m_Sensitivity;
        double yOffset = -mouseDelta.y * m_Sensitivity;

        m_Yaw += xOffset;
        m_Pitch += yOffset;

        m_Pitch = glm::clamp(m_Pitch, -89.0, 89.0);

        double yawRadians = glm::radians(m_Yaw);
        double pitchRadians = glm::radians(m_Pitch);

        glm::dvec3 direction(0.0);
        direction.x = cos(yawRadians) * cos(pitchRadians);
        direction.y = sin(pitchRadians);
        direction.z = sin(yawRadians) * cos(pitchRadians);
        m_CameraFront = glm::normalize(direction);
    }

    void EditorCamera::UpdateCamera(WindowService& windowService)
    {
        m_View = glm::lookAt(m_CameraPosition, m_CameraPosition + m_CameraFront, m_WorldUp);
        m_RotationOnlyView = glm::dmat4(glm::dmat3(m_View));

        glm::ivec2 windowSize = windowService.GetFramebufferSize();
        if (windowSize.x == 0 || windowSize.y == 0)
        {
            m_Projection = glm::dmat4(1.0);
        }
        else
        {
            m_Projection = glm::infinitePerspectiveRH_ZO(
                glm::radians(m_Fov), static_cast<double>(windowSize.x) / static_cast<double>(windowSize.y), m_Near);

            // Fix reverse-Z mapping
            m_Projection[2][2] = 0.0;
            m_Projection[3][2] = m_Near;
        }
    }
}  // namespace gce