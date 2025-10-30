#include "System/Test.h"

#include <Scene/Component/gceTransformComponent.h>
#include <Scene/Component/gceMeshComponent.h>
#include <Scene/Component/gceMaterialComponent.h>
#include <Scene/Component/gceRendererComponent.h>
#include <Scene/gceSceneSerializer.h>

namespace sandbox
{
    Test::Test(gce::Services& services)
        : m_ResourceManagerService(services.GetResourceManagerService()),
          m_SceneService(services.GetSceneService()),
          m_GraphicsService(services.GetGraphicsService()),
          m_InputService(services.GetInputService()),
          m_AssetImporterService(services.GetAssetImporterService()),
          m_DialogService(services.GetDialogService()),
          m_LoggerService(services.GetLoggerService())
    {
    }

    Test::~Test()
    {
    }

    void Test::Initialize()
    {
        CreateEntities();
        TestSerialization();
    }

    void Test::Update()
    {
    }

    void Test::Shutdown()
    {
    }

    void Test::CreateEntities()
    {
        auto& scene = m_SceneService.GetActiveScene();
        auto& registry = scene.GetRegistry();

        auto test = scene.CreateEntity("test");
        registry.emplace<gce::MeshComponent>(test, "Engine_CubeMesh");
        registry.emplace<gce::MaterialComponent>(test, "Engine_DefaultMaterial");
        registry.emplace<gce::RendererComponent>(test, gce::ShadingModel::UnlitTextured);

        auto platform = scene.CreateEntity("platform");
        registry.emplace<gce::MeshComponent>(platform, "Engine_CubeMesh");
        registry.emplace<gce::MaterialComponent>(platform, "Engine_DefaultMaterial");
        registry.emplace<gce::RendererComponent>(platform, gce::ShadingModel::UnlitTextured);

        auto& platformTransformComponent = registry.get<gce::TransformComponent>(platform);
        platformTransformComponent.m_LocalPosition = glm::vec3(0.f, -1.f, 0.f);
        platformTransformComponent.m_LocalScale = glm::vec3(10.f, 1.f, 10.f);
        scene.SetEntityTransformDirty(platform);
    }

    void Test::TestSerialization()
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        gce::TextFile targetFile;

        gce::SceneSerializer serializer;
        serializer.Serialize(activeScene, targetFile);

        m_LoggerService.Info("Serialized json: {}", targetFile.GetText());
    }
}  // namespace sandbox