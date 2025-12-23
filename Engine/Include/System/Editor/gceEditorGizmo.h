#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class EditorGizmo : public ISystem
    {
        public:
            EditorGizmo(Services& services);
            ~EditorGizmo() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            SceneService& m_SceneService;
            CameraService& m_CameraService;
    };
}  // namespace gce
