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
        const std::string defaultSceneID = "Engine_DefaultScene";

        CreateScene(defaultSceneID);
        ScheduleSceneSwitch(defaultSceneID);
        PerformSceneSwitch();
    }

    void SceneService::Shutdown()
    {
        m_OnSceneExits.clear();
        m_OnSceneEnters.clear();
        m_Scenes.clear();
    }

    bool SceneService::ShouldSceneChange()
    {
        return m_PendingSceneID.has_value();
    }

    void SceneService::SetSceneSerializer(const SceneSerializer& serializer)
    {
        m_SceneSerializer = serializer;
    }

    const SceneSerializer& SceneService::GetSceneSerializer() const
    {
        return m_SceneSerializer;
    }

    Resource<Scene>& SceneService::LoadScene(const std::filesystem::path& path)
    {
        if (!m_PathService.IsInsideProjectDirectory(path))
        {
            m_LoggerService.Error("Scene {} is not under project directory.", path.generic_string());
            GCE_THROW_EXCEPTION;
        }

        const auto id = m_PathService.GetPathRelativeToProjectDirectory(path).value().generic_string();

        if (HasScene(id))
        {
            m_LoggerService.Warning("Scene {} already exist.", id);
            return m_Scenes[id];
        }

        TextFile sceneFile;
        if (!sceneFile.LoadFromDisk(path))
        {
            m_LoggerService.Error("Scene {} could not loaded from file.", path.generic_string());
            GCE_THROW_EXCEPTION;
        }

        Resource<Scene> scene;
        m_SceneSerializer.Deserialize(*scene, sceneFile);

        scene.SetSource(id);

        m_Scenes[id] = std::move(scene);
        return m_Scenes[id];
    }

    bool SceneService::SaveScene(const std::string& id, const std::filesystem::path& path)
    {
        if (!HasScene(id))
        {
            m_LoggerService.Warning("Scene {} does not exist.", id);
            return false;
        }

        if (!m_PathService.IsInsideProjectDirectory(path))
        {
            m_LoggerService.Warning("Scene save path {} is not under project directory.", path.generic_string());
            return false;
        }

        auto& scene = GetScene(id);

        TextFile sceneFile;
        m_SceneSerializer.Serialize(*scene, sceneFile);

        if (!sceneFile.WriteToDisk(path))
        {
            m_LoggerService.Warning("Failed to save scene '{}' to '{}'.", id, path.generic_string());
            return false;
        }

        scene.SetSource(m_PathService.GetPathRelativeToProjectDirectory(path));

        return true;
    }

    Resource<Scene>& SceneService::CreateScene(const std::string& id)
    {
        if (HasScene(id))
        {
            m_LoggerService.Warning("Scene {} already exist.", id);
            return m_Scenes[id];
        }

        Resource<Scene> scene;
        scene->SetSceneName(id);

        m_Scenes[id] = std::move(scene);
        return m_Scenes[id];
    }

    bool SceneService::HasScene(const std::filesystem::path& id)
    {
        return m_Scenes.find(id.generic_string()) != m_Scenes.end();
    }

    bool SceneService::HasScene(const std::string& id)
    {
        return m_Scenes.find(id) != m_Scenes.end();
    }

    Resource<Scene>& SceneService::GetScene(const std::string& id)
    {
        if (!HasScene(id))
        {
            m_LoggerService.Error("Scene {} does not exist.", id);
            GCE_THROW_EXCEPTION;
        }

        return m_Scenes[id];
    }

    void SceneService::GetSceneIDs(std::vector<std::string>& ids)
    {
        ids.clear();
        ids.reserve(m_Scenes.size());
        for (const auto& [id, scene] : m_Scenes)
        {
            ids.push_back(id);
        }
    }

    bool SceneService::DestroyScene(const std::string& id)
    {
        if (m_ActiveSceneID == id)
        {
            m_LoggerService.Warning("Cannot destroy active scene.");
            return false;
        }

        if (m_PendingSceneID && *m_PendingSceneID == id)
        {
            m_LoggerService.Warning("Cannot destroy pending scene.");
            return false;
        }

        if (!HasScene(id))
        {
            m_LoggerService.Warning("Scene {} not found for deletion.", id);
            return false;
        }

        m_Scenes.erase(id);
        return true;
    }

    Scene& SceneService::GetActiveScene()
    {
        if (m_ActiveSceneID.empty() || !HasScene(m_ActiveSceneID))
        {
            m_LoggerService.Error("No active scene found.");
            GCE_THROW_EXCEPTION;
        }

        return *m_Scenes[m_ActiveSceneID];
    }

    const std::string& SceneService::GetActiveSceneID() const
    {
        return m_ActiveSceneID;
    }

    void SceneService::ScheduleSceneSwitch(const std::string& id)
    {
        if (!HasScene(id))
        {
            m_LoggerService.Warning("Scene cannot switch to {}. Scene does not exist.", id);
            return;
        }

        if (m_ActiveSceneID == id)
        {
            m_LoggerService.Warning("Cannot switch to current scene.");
            return;
        }

        m_PendingSceneID = id;

        m_LoggerService.Info("Scene {} scheduled for switch.", id);
    }

    void SceneService::CancelSceneSwitch()
    {
        if (m_PendingSceneID)
        {
            m_LoggerService.Info("Scene switch to {} cancelled.", *m_PendingSceneID);
            m_PendingSceneID.reset();
        }
    }

    void SceneService::PerformSceneSwitch()
    {
        for (const auto& onSceneExit : m_OnSceneExits)
        {
            onSceneExit(m_ActiveSceneID);
        }

        m_ActiveSceneID = *m_PendingSceneID;
        m_PendingSceneID.reset();

        m_LoggerService.Info("Scene switched to {}.", m_ActiveSceneID);

        for (const auto& onSceneEnter : m_OnSceneEnters)
        {
            onSceneEnter(m_ActiveSceneID);
        }
    }

    void SceneService::AddSceneSwitchHooks(std::function<void(const std::string&)> onSceneEnter,
                                           std::function<void(const std::string&)> onSceneExit)
    {
        if (onSceneEnter)
        {
            m_OnSceneEnters.push_back(std::move(onSceneEnter));
        }

        if (onSceneExit)
        {
            m_OnSceneExits.push_back(std::move(onSceneExit));
        }
    }
}  // namespace gce