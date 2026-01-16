#include "Core/gceSystemService.h"

#include <Core/gceException.h>

namespace gce
{
    SystemService::SystemService(LoggerService& loggerService, SimulationStateService& simulationStateService)
        : m_LoggerService(loggerService), m_SimulationStateService(simulationStateService)
    {
    }

    void SystemService::AddApplicationSystem(std::unique_ptr<ISystem> system, SimulationState executionStates)
    {
        SystemEntry entry;
        entry.m_System = std::move(system);
        entry.m_ExecutionStates = executionStates;

        m_ApplicationSystems.emplace_back(std::move(entry));
    }

    void SystemService::InitializeApplicationSystems()
    {
        for (auto& systemEntry : m_ApplicationSystems)
        {
            systemEntry.m_System->Initialize();
        }
    }

    void SystemService::UpdateApplicationSystems()
    {
        SimulationState state = m_SimulationStateService.GetCurrentState();

        for (auto& systemEntry : m_ApplicationSystems)
        {
            if (systemEntry.m_ExecutionStates & state)
            {
                systemEntry.m_System->Update();
            }
        }
    }

    void SystemService::ShutdownApplicationSystems()
    {
        for (auto iterator = m_ApplicationSystems.rbegin(); iterator != m_ApplicationSystems.rend(); ++iterator)
        {
            iterator->m_System->Shutdown();
        }
    }

    void SystemService::AddSceneSystem(const std::string& name, std::unique_ptr<ISystem> system)
    {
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

        SystemEntry entry;
        entry.m_System = std::move(system);
        entry.m_ExecutionStates = SimulationState::Running;

        m_SceneSystems.emplace(name, std::move(entry));
    }

    bool SystemService::HasSceneSystem(const std::string& name) const
    {
        return m_SceneSystems.find(name) != m_SceneSystems.end();
    }

    ISystem& SystemService::GetSceneSystem(const std::string& name)
    {
        if (!HasSceneSystem(name))
        {
            m_LoggerService.Error("System service does not have scene system named: {}.", name);
            GCE_THROW_EXCEPTION;
        }

        return *m_SceneSystems.at(name).m_System;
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