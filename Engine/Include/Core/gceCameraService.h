#pragma once

#include <glm/mat4x4.hpp>

namespace gce
{
    class CameraService
    {
        public:
            CameraService();

            void SetCameraFovInDegrees(double fovInDegrees);
            double GetCameraFovInDegrees() const;

            void SetCameraPosition(const glm::dvec3& cameraPosition);
            const glm::dvec3& GetCameraPosition() const;

            void SetCameraDirection(const glm::dvec3& cameraDirection);
            const glm::dvec3& GetCameraDirection() const;

            void SetViewMatrix(const glm::dmat4& view);
            const glm::dmat4& GetViewMatrix() const;
            glm::dmat4 GetRotationOnlyViewMatrix() const;

            void SetProjectionMatrix(const glm::dmat4& projection);
            const glm::dmat4& GetProjectionMatrix() const;

        private:
            double m_CameraFovInDegrees;
            glm::dvec3 m_CameraPosition;
            glm::dvec3 m_CameraDirection;

            glm::dmat4 m_ViewMatrix;
            glm::dmat4 m_ProjectionMatrix;
    };
}  // namespace gce