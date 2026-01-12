#pragma once

#include <glm/glm.hpp>

namespace gce
{
    class ICamera
    {
        public:
            virtual ~ICamera() = default;

            virtual void SetCameraFovInDegrees(double fovInDegrees) = 0;
            virtual double GetCameraFovInDegrees() const = 0;

            virtual void SetCameraPosition(const glm::dvec3& position) = 0;
            virtual const glm::dvec3& GetCameraPosition() const = 0;

            virtual void SetCameraDirection(const glm::dvec3& direction) = 0;
            virtual const glm::dvec3& GetCameraDirection() const = 0;

            virtual void SetCameraNearInMeters(double nearPlane) = 0;
            virtual double GetCameraNearInMeters() const = 0;

            virtual void SetCameraFarInMeters(double farPlane) = 0;
            virtual double GetCameraFarInMeters() const = 0;

            virtual const glm::dmat4& GetViewMatrix() const = 0;
            virtual const glm::dmat4& GetRotationOnlyMatrix() const = 0;
            virtual const glm::dmat4& GetProjectionMatrix() const = 0;
    };
}  // namespace gce