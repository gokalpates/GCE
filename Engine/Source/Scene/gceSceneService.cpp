#include "Scene/gceSceneService.h"

#include "Core/gceException.h"

namespace gce
{
    SceneService::SceneService(PathService& pathService, LoggerService& loggerService)
        : m_PathService(pathService), m_LoggerService(loggerService)
    {
    }

    void SceneService::Initialize()
    {
        const std::string defaultSceneName = "Default Scene";

        CreateScene(defaultSceneName);
        ScheduleSceneSwitch(defaultSceneName);
        PerformSceneSwitch();
    }

    void SceneService::Update()
    {
        if (!m_PendingSceneName)
        {
            return;
        }

        PerformSceneSwitch();
    }

    void SceneService::Shutdown()
    {
        m_Listeners.clear();
        m_Scenes.clear();
    }

    void SceneService::AddSceneChangeListener(const std::function<void()>& onSceneChange)
    {
        m_Listeners.push_back(onSceneChange);
    }

    void SceneService::SetSceneSerializer(const SceneSerializer& serializer)
    {
        m_SceneSerializer = serializer;
    }

    Resource<Scene>& SceneService::LoadScene(const std::filesystem::path& path)
    {
        if (!m_PathService.IsInsideProjectDirectory(path))
        {
            m_LoggerService.Error("Scene {} is not under project directory.", path.string());
            GCE_THROW_EXCEPTION;
        }

        const auto key = m_PathService.GetPathRelativeToProjectDirectory(path).value().string();

        if (HasScene(key))
        {
            m_LoggerService.Warning("Scene {} already exist.", key);
            return m_Scenes[key];
        }

        TextFile sceneFile;
        if (!sceneFile.LoadFromDisk(path))
        {
            m_LoggerService.Error("Scene {} could not loaded from file.", path.string());
            GCE_THROW_EXCEPTION;
        }

        Resource<Scene> scene;
        m_SceneSerializer.Deserialize(scene.Get(), sceneFile);

        scene.SetSource(key);

        m_Scenes[key] = std::move(scene);
        return m_Scenes[key];
    }

    bool SceneService::SaveScene(const std::string& name, const std::filesystem::path& path)
    {
        if (!HasScene(name))
        {
            m_LoggerService.Warning("Scene {} does not exist.", name);
            return false;
        }

        if (!m_PathService.IsInsideProjectDirectory(path))
        {
            m_LoggerService.Warning("Scene save path {} is not under project directory.", path.string());
            return false;
        }

        auto& scene = GetScene(name);

        TextFile sceneFile;
        m_SceneSerializer.Serialize(scene.Get(), sceneFile);

        if (!sceneFile.WriteToDisk(path))
        {
            m_LoggerService.Warning("Failed to save scene '{}' to '{}'.", name, path.string());
            return false;
        }

        scene.SetSource(m_PathService.GetPathRelativeToProjectDirectory(path));

        return true;
    }

    Resource<Scene>& SceneService::CreateScene(const std::string& name)
    {
        if (HasScene(name))
        {
            m_LoggerService.Warning("Scene {} already exist.", name);
            return m_Scenes[name];
        }

        Resource<Scene> scene;
        scene->SetName(name);

        m_Scenes[name] = std::move(scene);
        return m_Scenes[name];
    }

    bool SceneService::HasScene(const std::filesystem::path& path)
    {
        return m_Scenes.find(path.string()) != m_Scenes.end();
    }

    bool SceneService::HasScene(const std::string& name)
    {
        return m_Scenes.find(name) != m_Scenes.end();
    }

    Resource<Scene>& SceneService::GetScene(const std::string& name)
    {
        if (!HasScene(name))
        {
            m_LoggerService.Error("Scene {} does not exist.", name);
            GCE_THROW_EXCEPTION;
        }

        return m_Scenes[name];
    }

    void SceneService::GetSceneNames(std::vector<std::string>& names)
    {
        names.clear();
        names.reserve(m_Scenes.size());
        for (const auto& [name, scene] : m_Scenes)
        {
            names.push_back(name);
        }
    }

    bool SceneService::DestroyScene(const std::string& name)
    {
        if (m_ActiveSceneName == name)
        {
            m_LoggerService.Warning("Cannot destroy active scene.");
            return false;
        }

        if (m_PendingSceneName && *m_PendingSceneName == name)
        {
            m_LoggerService.Warning("Cannot destroy pending scene.");
            return false;
        }

        if (!HasScene(name))
        {
            m_LoggerService.Warning("Scene {} not found for deletion.", name);
            return false;
        }

        m_Scenes.erase(name);
        return true;
    }

    Scene& SceneService::GetActiveScene()
    {
        if (m_ActiveSceneName.empty() || !HasScene(m_ActiveSceneName))
        {
            m_LoggerService.Error("No active scene found.");
            GCE_THROW_EXCEPTION;
        }

        return m_Scenes[m_ActiveSceneName].Get();
    }

    const std::string& SceneService::GetActiveSceneName() const
    {
        return m_ActiveSceneName;
    }

    void SceneService::ScheduleSceneSwitch(const std::string& name)
    {
        if (!HasScene(name))
        {
            m_LoggerService.Warning("Scene cannot switch to {}. Scene does not exist.", name);
            return;
        }

        if (m_ActiveSceneName == name)
        {
            m_LoggerService.Warning("Cannot switch to current scene.");
            return;
        }

        m_PendingSceneName = name;

        m_LoggerService.Info("Scene {} scheduled for switch.", name);
    }

    void SceneService::PerformSceneSwitch()
    {
        m_ActiveSceneName = *m_PendingSceneName;
        m_PendingSceneName.reset();

        for (auto& listener : m_Listeners)
        {
            listener();
        }

        m_LoggerService.Info("Scene switched to {}", m_ActiveSceneName);
    }
}  // namespace gce