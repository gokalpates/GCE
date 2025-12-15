#include "Core/gceSystemService.h"

#include <Core/gceException.h>

namespace gce
{
    SystemService::SystemService(LoggerService& loggerService) : m_LoggerService(loggerService)
    {
    }

    void SystemService::AddSystem(const std::string& name, std::unique_ptr<ISystem> system, SystemType type)
    {
        if (type == SystemType::Application)
        {
            m_ApplicationSystems.emplace_back(std::move(system));
            return;
        }

        if (name.empty())
        {
            m_LoggerService.Error("Could not add scene system. Scene system should have a name.");
            GCE_THROW_EXCEPTION;
        }

        if (HasSceneSystem(name))
        {
            m_LoggerService.Warning("System service already has a scene system named '{}'.", name);
            return;
        }

        m_SceneSystems.emplace(name, std::move(system));
    }

    void SystemService::InitializeApplicationSystems()
    {
        for (auto& system : m_ApplicationSystems)
        {
            system->Initialize();
        }
    }

    void SystemService::UpdateApplicationSystems()
    {
        for (auto& system : m_ApplicationSystems)
        {
            system->Update();
        }
    }

    void SystemService::ShutdownApplicationSystems()
    {
        for (auto iterator = m_ApplicationSystems.rbegin(); iterator != m_ApplicationSystems.rend(); ++iterator)
        {
            iterator->get()->Shutdown();
        }
    }

    bool SystemService::HasSceneSystem(const std::string& name)
    {
        return m_SceneSystems.find(name) != m_SceneSystems.end();
    }

    ISystem& SystemService::GetSceneSystem(const std::string& name)
    {
        if (!HasSceneSystem(name))
        {
            m_LoggerService.Error("System service already does not have scene system named: {}.", name);
            GCE_THROW_EXCEPTION;
        }

        return *m_SceneSystems[name];
    }

    void SystemService::GetSceneSystemNames(std::vector<std::string>& names)
    {
        names.clear();
        names.reserve(m_SceneSystems.size());
        for (const auto& [name, system] : m_SceneSystems)
        {
            names.push_back(name);
        }
    }
}  // namespace gce