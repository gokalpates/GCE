#include "System/Editor/gceEditorCameraSystem.h"

#include <imgui.h>
#include <glm/gtc/matrix_transform.hpp>

namespace gce
{
    EditorCameraSystem::EditorCameraSystem(gce::Services& services)
        : m_WindowService(services.GetWindowService()),
          m_CameraService(services.GetCameraService()),
          m_StatisticsService(services.GetStatisticsService()),
          m_InputService(services.GetInputService())
    {
    }

    EditorCameraSystem::~EditorCameraSystem()
    {
    }

    void EditorCameraSystem::Initialize()
    {
        m_CameraService.SetActiveCamera(&m_EditorCamera);
    }

    void EditorCameraSystem::Update()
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
            }

            auto deltaTimeInSeconds = m_StatisticsService.GetDeltaTimeAsSeconds();

            m_EditorCamera.HandleKeyboardInputs(m_InputService, deltaTimeInSeconds);
            m_EditorCamera.HandleMouseInputs(m_InputService);
        }

        m_EditorCamera.UpdateCamera(m_WindowService);
    }

    void EditorCameraSystem::Shutdown()
    {
    }

    void EditorCameraSystem::DrawCameraPanel()
    {
        if (ImGui::Begin("Editor Camera"))
        {
            auto cameraPosition = m_EditorCamera.GetCameraPosition();
            auto cameraFront = m_EditorCamera.GetCameraDirection();
            auto cameraFov = m_EditorCamera.GetCameraFov();
            auto cameraSensitivity = m_EditorCamera.GetCameraSensitivity();
            auto cameraSpeed = m_EditorCamera.GetCameraSpeed();
            auto cameraNear = m_EditorCamera.GetCameraNear();
            auto cameraFar = m_EditorCamera.GetCameraFar();

            ImGui::InputScalarN("Position", ImGuiDataType_Double, &cameraPosition[0], 3);
            ImGui::InputScalarN("Front", ImGuiDataType_Double, &cameraFront[0], 3);
            ImGui::InputDouble("Fov (degrees)", &cameraFov);
            ImGui::InputDouble("Sensitivity", &cameraSensitivity);
            ImGui::InputDouble("Speed (meters per second)", &cameraSpeed, 1.0, 10.0);
            ImGui::InputDouble("Near (meters)", &cameraNear);
            ImGui::InputDouble("Far (meters)", &cameraFar);

            m_EditorCamera.SetCameraPosition(cameraPosition);
            m_EditorCamera.SetCameraDirection(cameraFront);
            m_EditorCamera.SetCameraFov(cameraFov);
            m_EditorCamera.SetCameraSensitivity(cameraSensitivity);
            m_EditorCamera.SetCameraSpeed(cameraSpeed);
            m_EditorCamera.SetCameraNear(cameraNear);
            m_EditorCamera.SetCameraFar(cameraFar);
        }
        ImGui::End();
    }
}  // namespace gce