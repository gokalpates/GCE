#include "System/Test.h"

#include <imgui.h>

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
          m_LoggerService(services.GetLoggerService()),
          m_PathService(services.GetPathService())
    {
    }

    Test::~Test()
    {
    }

    void Test::Initialize()
    {
        CreateEntities();
    }

    void Test::Update()
    {
        DrawGUI();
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

    void Test::DrawGUI()
    {
        ImGui::Begin("Test System GUI");

        auto& activeScene = m_SceneService.GetActiveScene();

        if (ImGui::Button("Serialize scene"))
        {
            gce::SceneSerializer serializer;
            serializer.Serialize(activeScene, m_SerializedText);
        }

        ImGui::SameLine();

        if (ImGui::Button("Save to file"))
        {
            auto saveDirectory = m_DialogService.SaveFile(
                "Save to", (m_PathService.GetProjectDirectory() / activeScene.GetName()).replace_extension("gce").string());
            if (saveDirectory)
            {
                m_SerializedText.WriteToDisk(saveDirectory.value());
            }
        }

        ImGui::SameLine();

        if (ImGui::Button("Clear current scene"))
        {
            activeScene.Clear();
        }

        ImGui::SameLine();

        if (ImGui::Button("Load from file"))
        {
            auto loadDirectory = m_DialogService.OpenFile("Load from", m_PathService.GetProjectDirectory().string());
            if (loadDirectory)
            {
                m_SerializedText.LoadFromDisk(loadDirectory.value());

                activeScene.Clear();

                gce::SceneSerializer serializer;
                serializer.Deserialize(activeScene, m_SerializedText);
            }
        }

        if (!m_SerializedText.GetText().empty())
        {
            ImGui::PushID("ID");
            ImGui::InputTextMultiline("", m_SerializedText.GetText().data(), m_SerializedText.GetText().size() + 1u,
                                      ImVec2(500, 1000), ImGuiInputTextFlags_ReadOnly);
            ImGui::PopID();
        }

        ImGui::End();
    }
}  // namespace sandbox