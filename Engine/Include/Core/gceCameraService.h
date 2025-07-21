#pragma once

#include <glm/mat4x4.hpp>

namespace gce
{
    class CameraService
    {
        public:
            CameraService();

            void SetCameraFovInDegrees(float fovInDegrees);
            float GetCameraFovInDegrees() const;

            void SetCameraPosition(const glm::vec3& cameraPosition);
            const glm::vec3& GetCameraPosition() const;

            void SetCameraDirection(const glm::vec3& cameraDirection);
            const glm::vec3& GetCameraDirection() const;

            void SetViewMatrix(const glm::mat4& view);
            const glm::mat4& GetViewMatrix() const;

            void SetProjectionMatrix(const glm::mat4& projection);
            const glm::mat4& GetProjectionMatrix() const;

        private:
            float m_CameraFovInDegrees;
            glm::vec3 m_CameraPosition;
            glm::vec3 m_CameraDirection;

            glm::mat4 m_ViewMatrix;
            glm::mat4 m_ProjectionMatrix;
    };
}  // namespace gce