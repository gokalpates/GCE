#pragma once

#include <glm/glm.hpp>

namespace gce
{
    class ICamera
    {
        public:
            virtual ~ICamera() = default;

            virtual void SetCameraFov(double fovInDegrees) = 0;
            virtual double GetCameraFov() const = 0;

            virtual void SetCameraPosition(const glm::dvec3& position) = 0;
            virtual const glm::dvec3& GetCameraPosition() const = 0;

            virtual void SetCameraDirection(const glm::dvec3& direction) = 0;
            virtual const glm::dvec3& GetCameraDirection() const = 0;

            virtual void SetCameraNear(double nearPlaneInMeters) = 0;
            virtual double GetCameraNear() const = 0;

            virtual void SetCameraFar(double farPlaneInMeters) = 0;
            virtual double GetCameraFar() const = 0;

            virtual const glm::dmat4& GetViewMatrix() const = 0;
            virtual const glm::dmat4& GetRotationOnlyViewMatrix() const = 0;

            virtual const glm::dmat4& GetProjectionMatrix() const = 0;
    };
}  // namespace gce