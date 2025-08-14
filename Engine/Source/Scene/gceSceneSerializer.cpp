#include "Scene/gceSceneSerializer.h"

namespace gce
{
    SceneSerializer::SceneSerializer(const std::unordered_map<std::string, ComponentSerializer>& extraSerializers)
    {
        RegisterEngineComponentSerializers();

        for (const auto& [name, serializer] : extraSerializers)
        {
            m_ComponentSerializers.insert_or_assign(name, serializer);
        }
    }

    void SceneSerializer::Serialize(const Scene& scene, TextFile& outputJson)
    {
    }

    void SceneSerializer::Deserialize(Scene& scene, const TextFile& inputJson)
    {
    }
    void SceneSerializer::RegisterEngineComponentSerializers()
    {
    }
}  // namespace gce