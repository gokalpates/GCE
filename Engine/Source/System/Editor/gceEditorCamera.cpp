#include "System/Editor/gceEditorCamera.h"

#include <imgui.h>
#include <glm/gtc/matrix_transform.hpp>

namespace gce
{
    EditorCamera::EditorCamera(gce::Services& services)
        : m_WindowService(services.GetWindowService()),
          m_CameraService(services.GetCameraService()),
          m_StatisticsService(services.GetStatisticsService()),
          m_InputService(services.GetInputService()),
          m_FirstTouch(true),
          m_Fov(45.0),
          m_Sensitivity(0.1),
          m_CameraSpeed(1.0),
          m_Near(0.1),
          m_Far(100.0),
          m_CameraPosition(0.0, 0.0, 0.0),
          m_CameraFront(0.0, 0.0, -1.0),
          m_WorldUp(0.0, 1.0, 0.0),
          m_Yaw(-90.0),
          m_Pitch(0.0),
          m_LastX(static_cast<double>(m_WindowService.GetFramebufferSize().x) / 2.0),
          m_LastY(static_cast<double>(m_WindowService.GetFramebufferSize().y) / 2.0),
          m_View(1.0),
          m_Projection(1.0)
    {
    }

    EditorCamera::~EditorCamera()
    {
    }

    void EditorCamera::Initialize()
    {
    }

    void EditorCamera::Update()
    {
        DrawCameraPanel();

        bool isMiddleMousePressed = m_InputService.IsMouseButtonPressed(SDL_BUTTON_MIDDLE);
        bool isMiddleMouseReleased = m_InputService.IsMouseButtonReleased(SDL_BUTTON_MIDDLE);

        if (isMiddleMouseReleased && !m_InputService.IsCursorEnabled())
        {
            m_InputService.EnableCursor();
        }

        if (isMiddleMousePressed)
        {
            if (m_InputService.IsCursorEnabled())
            {
                m_InputService.DisableCursor();
                m_FirstTouch = true;
            }

            HandleKeyboardInputs();
            HandleMouseInputs();
        }

        UpdateCamera();
    }

    void EditorCamera::Shutdown()
    {
    }

    void EditorCamera::DrawCameraPanel()
    {
        if (ImGui::Begin("Editor Camera"))
        {
            ImGui::InputScalarN("Position", ImGuiDataType_Double, &m_CameraPosition[0], 3);
            ImGui::InputScalarN("Front", ImGuiDataType_Double, &m_CameraFront[0], 3);
            ImGui::InputDouble("Fov (degrees)", &m_Fov);
            ImGui::InputDouble("Sensitivity", &m_Sensitivity);
            ImGui::InputDouble("Speed (meters per second)", &m_CameraSpeed, 1.0, 10.0);
            ImGui::InputDouble("Near (meters)", &m_Near);
            ImGui::InputDouble("Far (meters)", &m_Far);
        }
        ImGui::End();
    }

    void EditorCamera::HandleKeyboardInputs()
    {
        double deltaTimeInSeconds = m_StatisticsService.GetDeltaTimeAsSeconds();

        glm::dvec3 cameraRight = glm::normalize(glm::cross(m_CameraFront, m_WorldUp));

        if (m_InputService.IsKeyPressed(SDL_SCANCODE_W))
        {
            m_CameraPosition += m_CameraSpeed * m_CameraFront * deltaTimeInSeconds;
        }
        if (m_InputService.IsKeyPressed(SDL_SCANCODE_S))
        {
            m_CameraPosition -= m_CameraSpeed * m_CameraFront * deltaTimeInSeconds;
        }
        if (m_InputService.IsKeyPressed(SDL_SCANCODE_D))
        {
            m_CameraPosition += m_CameraSpeed * cameraRight * deltaTimeInSeconds;
        }
        if (m_InputService.IsKeyPressed(SDL_SCANCODE_A))
        {
            m_CameraPosition -= m_CameraSpeed * cameraRight * deltaTimeInSeconds;
        }
    }

    void EditorCamera::HandleMouseInputs()
    {
        auto mousePosition = m_InputService.GetMousePosition();

        if (m_FirstTouch)
        {
            m_LastX = mousePosition.x;
            m_LastY = mousePosition.y;
            m_FirstTouch = false;
        }

        double xOffset = mousePosition.x - m_LastX;
        double yOffset = m_LastY - mousePosition.y;
        m_LastX = mousePosition.x;
        m_LastY = mousePosition.y;

        constexpr double deadZone = 0.001;
        if (glm::abs(xOffset) < deadZone && glm::abs(yOffset) < deadZone)
        {
            return;
        }

        xOffset *= m_Sensitivity;
        yOffset *= m_Sensitivity;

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

    void EditorCamera::UpdateCamera()
    {
        m_CameraService.SetCameraPosition(m_CameraPosition);
        m_CameraService.SetCameraDirection(m_CameraFront);

        m_View = glm::lookAt(m_CameraPosition, m_CameraPosition + m_CameraFront, m_WorldUp);
        m_CameraService.SetViewMatrix(m_View);

        glm::ivec2 windowSize = m_WindowService.GetFramebufferSize();
        if (windowSize.x == 0 || windowSize.y == 0)
        {
            m_Projection = glm::dmat4(1.0);
        }
        else
        {
            m_Projection = glm::perspective(
                glm::radians(m_Fov), static_cast<double>(windowSize.x) / static_cast<double>(windowSize.y), m_Near, m_Far);
        }

        m_CameraService.SetCameraFovInDegrees(m_Fov);
        m_CameraService.SetProjectionMatrix(m_Projection);
    }
}  // namespace gce