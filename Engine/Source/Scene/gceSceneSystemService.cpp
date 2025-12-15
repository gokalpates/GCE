#include "Scene/gceSceneSystemService.h"

namespace gce
{
    SceneSystemService::SceneSystemService(LoggerService& loggerService) : m_LoggerService(loggerService)
    {
    }

    void SceneSystemService::RunOnSceneInitialize(const std::optional<std::string>& name)
    {
        if (!name)
        {
            return;
        }

        auto iterator = m_Systems.find(*name);
        if (iterator == m_Systems.end())
        {
            m_LoggerService.Warning("Scene system '{}' called for initialize but it does not exist.", *name);
            return;
        }

        iterator->second->Initialize();
    }

    void SceneSystemService::RunOnSceneUpdate(const std::optional<std::string>& name)
    {
        if (!name)
        {
            return;
        }

        auto iterator = m_Systems.find(*name);
        if (iterator == m_Systems.end())
        {
            m_LoggerService.Warning("Scene system '{}' called for update but it does not exist.", *name);
            return;
        }

        iterator->second->Update();
    }

    void SceneSystemService::RunOnSceneShutdown(const std::optional<std::string>& name)
    {
        if (!name)
        {
            return;
        }

        auto iterator = m_Systems.find(*name);
        if (iterator == m_Systems.end())
        {
            m_LoggerService.Warning("Scene system '{}' called for shutdown but it does not exist.", *name);
            return;
        }

        iterator->second->Shutdown();
    }

    void SceneSystemService::AddSystem(const std::string& name, std::unique_ptr<ISystem> system)
    {
        if (HasSystem(name))
        {
            m_LoggerService.Warning("Scene system with name '{}' already exist.", name);
            return;
        }

        m_Systems.emplace(name, std::move(system));
    }

    bool SceneSystemService::HasSystem(const std::string& name)
    {
        return m_Systems.find(name) != m_Systems.end();
    }

    void SceneSystemService::GetSystemNames(std::vector<std::string>& names)
    {
        names.clear();
        names.reserve(m_Systems.size());
        for (const auto& [name, system] : m_Systems)
        {
            names.push_back(name);
        }
    }
}  // namespace gce