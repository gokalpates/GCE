#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"
#include "Feature/Camera/EditorCamera.h"

namespace gce
{
    class EditorCameraSystem : public gce::ISystem
    {
        public:
            EditorCameraSystem(gce::Services& services);
            ~EditorCameraSystem() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void DrawCameraPanel();

            WindowService& m_WindowService;
            CameraService& m_CameraService;
            StatisticsService& m_StatisticsService;
            InputService& m_InputService;

            EditorCamera m_EditorCamera;
    };
}  // namespace gce