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

            double m_Fov;
            double m_Sensitivity;
            double m_CameraSpeed;
            double m_Near;
            double m_Far;

            glm::dvec3 m_CameraPosition;
            glm::dvec3 m_CameraFront;
            glm::dvec3 m_WorldUp;

            double m_Yaw;
            double m_Pitch;
            double m_LastX;
            double m_LastY;

            glm::dmat4 m_View;
            glm::dmat4 m_Projection;
	};
}