#pragma once

#include "Scene/gceScene.h"

namespace gce
{
    class SceneService
    {
        public:
            SceneService() = default;

            Scene& GetActiveScene();

        private:
            Scene m_Scene;
    };
}  // namespace gce