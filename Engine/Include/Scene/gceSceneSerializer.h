#pragma once

#include "Scene/gceScene.h"
#include "Core/gceTextFile.h"

namespace gce
{
    class SceneSerializer
    {
        public:
            SceneSerializer();

            void Serialize(const Scene& scene, TextFile& outputJson);
            void Deserialize(Scene& scene, const TextFile& inputJson);

        private:
    };
}  // namespace gce