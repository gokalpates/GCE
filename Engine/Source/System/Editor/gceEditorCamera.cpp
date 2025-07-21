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
          m_Fov(45.f),
          m_Sensitivity(0.1f),
          m_CameraSpeed(1.f),
          m_Near(0.1f),
          m_Far(100.f),
          m_CameraPosition(0.f, 0.f, 0.f),
          m_CameraFront(0.f, 0.f, -1.f),
          m_WorldUp(0.f, 1.f, 0.f),
          m_Yaw(-90.f),
          m_Pitch(0.f),
          m_LastX(static_cast<float>(m_WindowService.GetFramebufferSize().x) / 2.f),
          m_LastY(static_cast<float>(m_WindowService.GetFramebufferSize().y) / 2.f),
          m_View(1.f),
          m_Projection(1.f)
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

        bool isMiddleMousePressed = m_InputService.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_MIDDLE);
        bool isMiddleMouseReleased = m_InputService.IsMouseButtonReleased(GLFW_MOUSE_BUTTON_MIDDLE);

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
            ImGui::InputFloat3("Position", &m_CameraPosition[0], "%.3f");
            ImGui::InputFloat3("Front", &m_CameraFront[0], "%.3f");
            ImGui::InputFloat("Fov (degrees)", &m_Fov);
            ImGui::InputFloat("Sensitivity", &m_Sensitivity);
            ImGui::InputFloat("Speed (meters per second)", &m_CameraSpeed, 1.f, 10.f);
            ImGui::InputFloat("Near (meters)", &m_Near);
            ImGui::InputFloat("Far (meters)", &m_Far);
        }
        ImGui::End();
    }

    void EditorCamera::HandleKeyboardInputs()
    {
        float deltaTimeInSeconds = m_StatisticsService.GetDeltaTimeAsSeconds();

        glm::vec3 cameraRight = glm::normalize(glm::cross(m_CameraFront, m_WorldUp));

        if (m_InputService.IsKeyPressed(GLFW_KEY_W))
        {
            m_CameraPosition += m_CameraSpeed * m_CameraFront * deltaTimeInSeconds;
        }
        if (m_InputService.IsKeyPressed(GLFW_KEY_S))
        {
            m_CameraPosition -= m_CameraSpeed * m_CameraFront * deltaTimeInSeconds;
        }
        if (m_InputService.IsKeyPressed(GLFW_KEY_D))
        {
            m_CameraPosition += m_CameraSpeed * cameraRight * deltaTimeInSeconds;
        }
        if (m_InputService.IsKeyPressed(GLFW_KEY_A))
        {
            m_CameraPosition -= m_CameraSpeed * cameraRight * deltaTimeInSeconds;
        }
    }

    void EditorCamera::HandleMouseInputs()
    {
        auto mousePosition = m_InputService.GetMousePosition();

        if (m_FirstTouch)
        {
            m_LastX = static_cast<float>(mousePosition.x);
            m_LastY = static_cast<float>(mousePosition.y);
            m_FirstTouch = false;
        }

        float xOffset = static_cast<float>(mousePosition.x) - m_LastX;
        float yOffset = m_LastY - static_cast<float>(mousePosition.y);
        m_LastX = static_cast<float>(mousePosition.x);
        m_LastY = static_cast<float>(mousePosition.y);

        constexpr float deadZone = 0.001f;
        if (glm::abs(xOffset) < deadZone && glm::abs(yOffset) < deadZone)
        {
            return;
        }

        xOffset *= m_Sensitivity;
        yOffset *= m_Sensitivity;

        m_Yaw += xOffset;
        m_Pitch += yOffset;

        m_Pitch = glm::clamp(m_Pitch, -89.0f, 89.0f);

        float yawRadians = glm::radians(m_Yaw);
        float pitchRadians = glm::radians(m_Pitch);

        glm::vec3 direction;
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
            m_Projection = glm::mat4(1.f);
        }
        else
        {
            m_Projection = glm::perspective(glm::radians(m_Fov),
                                            static_cast<float>(windowSize.x) / static_cast<float>(windowSize.y), m_Near, m_Far);
        }

        m_CameraService.SetCameraFovInDegrees(m_Fov);
        m_CameraService.SetProjectionMatrix(m_Projection);
    }
}  // namespace gce