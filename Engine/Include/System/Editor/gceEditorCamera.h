#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
	class EditorCamera : public gce::ISystem
	{
        public:
            EditorCamera(gce::Services& services);
            ~EditorCamera() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void DrawCameraPanel();
            void HandleKeyboardInputs();
            void HandleMouseInputs();
            void UpdateCamera();

            WindowService& m_WindowService;
            CameraService& m_CameraService;
            StatisticsService& m_StatisticsService;
            InputService& m_InputService;

            bool m_FirstTouch;

            float m_Fov;
            float m_Sensitivity;
            float m_CameraSpeed;
            float m_Near;
            float m_Far;

            glm::vec3 m_CameraPosition;
            glm::vec3 m_CameraFront;
            glm::vec3 m_WorldUp;

            float m_Yaw;
            float m_Pitch;
            float m_LastX;
            float m_LastY;

            glm::mat4 m_View;
            glm::mat4 m_Projection;
	};
}