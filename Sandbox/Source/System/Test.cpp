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
        : m_PathService(services.GetPathService()),
          m_SceneService(services.GetSceneService()),
          m_DialogService(services.GetDialogService())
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
        // auto& scene = m_SceneService.GetActiveScene();
        // auto& registry = scene.GetRegistry();

        // auto test = scene.CreateEntity("test");
        // registry.emplace<gce::MeshComponent>(test, "Engine_CubeMesh");
        // registry.emplace<gce::MaterialComponent>(test, "Engine_DefaultMaterial");
        // registry.emplace<gce::RendererComponent>(test, gce::ShadingModel::UnlitTextured);

        // auto platform = scene.CreateEntity("platform");
        // registry.emplace<gce::MeshComponent>(platform, "Engine_CubeMesh");
        // registry.emplace<gce::MaterialComponent>(platform, "Engine_DefaultMaterial");
        // registry.emplace<gce::RendererComponent>(platform, gce::ShadingModel::UnlitTextured);

        // auto& platformTransformComponent = registry.get<gce::TransformComponent>(platform);
        // platformTransformComponent.m_LocalPosition = glm::vec3(0.f, -1.f, 0.f);
        // platformTransformComponent.m_LocalScale = glm::vec3(10.f, 1.f, 10.f);
        // scene.SetEntityTransformDirty(platform);
    }

    void Test::DrawGUI()
    {
        ImGui::Begin("Test System GUI");

        const auto& sceneName = m_SceneService.GetActiveSceneName();
        ImGui::Text("Active scene name %s", sceneName.c_str());

        auto projectDirectory = m_PathService.GetProjectDirectory().string();

        if (ImGui::Button("Save"))
        {
            auto savingPath = m_DialogService.SaveFile("Save scene..", projectDirectory);
            if (savingPath)
            {
                m_SceneService.SaveScene(sceneName, *savingPath);
            }
        }

        if (ImGui::Button("Load"))
        {
            auto loadingPath = m_DialogService.OpenFile("Load scene..", projectDirectory);
            if (loadingPath)
            {
                m_SceneService.LoadScene(*loadingPath);

                auto relativeDirectory = m_PathService.GetPathRelativeToProjectDirectory(*loadingPath).value().string();
                m_SceneService.ScheduleSceneSwitch(relativeDirectory);
            }
        }

        ImGui::End();
    }
}  // namespace sandbox