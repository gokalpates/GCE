#pragma once

#include <unordered_map>
#include <string>

#include "Scene/gceScene.h"
#include "Core/gceTextFile.h"
#include "Scene/gceComponentSerializer.h"

namespace gce
{
    class SceneSerializer
    {
        public:
            SceneSerializer(const std::unordered_map<std::string, ComponentSerializer>& extraSerializers = {});

            void Serialize(const Scene& scene, TextFile& outputJson);
            void Deserialize(Scene& scene, const TextFile& inputJson);

        private:
            void RegisterEngineComponentSerializers();

            std::unordered_map<std::string, ComponentSerializer> m_ComponentSerializers;
    };
}  // namespace gce