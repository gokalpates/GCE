#include "Scene/gceSceneService.h"

#include "Core/gceException.h"

namespace gce
{
    SceneService::SceneService(LoggerService& loggerService) : m_LoggerService(loggerService), m_IsSceneJustChanged(false)
    {
    }

    void SceneService::Initialize()
    {
        constexpr std::string defaultSceneName = "Default Scene";

        CreateScene(defaultSceneName);
        SwitchScene(defaultSceneName);
    }

    void SceneService::Update()
    {
        m_IsSceneJustChanged = false;

        if (!m_PendingSceneName.has_value())
        {
            return;
        }

        const std::string name = m_PendingSceneName.value();

        if (!HasScene(name))
        {
            m_LoggerService.Warning("Cannot switch to pending scene '{}'. Scene does not exist.", name);
            return;
        }

        m_ActiveSceneName = name;
        m_PendingSceneName.reset();
        m_IsSceneJustChanged = true;

        m_LoggerService.Info("Switched to scene '{}'.", name);
    }

    void SceneService::Shutdown()
    {
        m_Scenes.clear();
    }

    void SceneService::SetSceneSerializer(const SceneSerializer& serializer)
    {
        m_Serializer = serializer;
    }

    Scene& SceneService::CreateScene(const std::string& name)
    {
        if (name.empty())
        {
            m_LoggerService.Error("Scene name cannot be empty.");
            GCE_THROW_EXCEPTION;
        }

        if (HasScene(name))
        {
            m_LoggerService.Warning("Scene with name '{}' already exist.", name);
            return m_Scenes.at(name);
        }

        auto& scene = m_Scenes[name];
        scene.SetName(name);

        return scene;
    }

    bool SceneService::HasScene(const std::string& name)
    {
        return m_Scenes.find(name) != m_Scenes.end();
    }

    Scene& SceneService::GetScene(const std::string& name)
    {
        if (!HasScene(name))
        {
            m_LoggerService.Error("Scene '{}' not found.", name);
            GCE_THROW_EXCEPTION;
        }

        return m_Scenes.at(name);
    }

    bool SceneService::DestroyScene(const std::string& name)
    {
        if (HasScene(name))
        {
            m_Scenes.erase(name);
            return true;
        }

        m_LoggerService.Warning("Scene '{}' not found for deletion.", name);
        return false;
    }

    void SceneService::SwitchScene(const std::string& name)
    {
        if (!HasScene(name))
        {
            m_LoggerService.Warning("Cannot switch to scene '{}'. Scene does not exist.", name);
            return;
        }

        m_PendingSceneName = name;

        m_LoggerService.Info("Scene will switch to '{}' next frame.", name);
    }

    Scene& SceneService::GetActiveScene()
    {
        return m_Scenes.at(m_ActiveSceneName);
    }
}  // namespace gce