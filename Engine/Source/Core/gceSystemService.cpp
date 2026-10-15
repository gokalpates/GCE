#include "Core/gceSystemService.h"

#include <Core/gceException.h>

namespace gce
{
    SystemService::SystemService(LoggerService& loggerService, SimulationStateService& simulationStateService)
        : m_LoggerService(loggerService), m_SimulationStateService(simulationStateService), m_RenderSystem(nullptr)
    {
    }

    void SystemService::AddApplicationSystem(std::unique_ptr<ISystem> system, SimulationState executionStates)
    {
        m_ApplicationSystems.emplace_back(std::move(system), executionStates);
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
        auto currentState = m_SimulationStateService.GetCurrentState();

        for (auto& systemEntry : m_ApplicationSystems)
        {
            if (currentState & systemEntry.m_ExecutionStates)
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

    void SystemService::SetRenderSystem(std::unique_ptr<ISystem> system)
    {
        m_RenderSystem = std::move(system);
    }

    void SystemService::InitializeRenderSystem()
    {
        if (m_RenderSystem)
        {
            m_RenderSystem->Initialize();
        }
    }

    void SystemService::UpdateRenderSystem()
    {
        if (m_RenderSystem)
        {
            m_RenderSystem->Update();
        }
    }

    void SystemService::ShutdownRenderSystem()
    {
        if (m_RenderSystem)
        {
            m_RenderSystem->Shutdown();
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

        m_SceneSystems.try_emplace(name, std::move(system), SimulationState::Running);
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

    void SystemService::GetSceneSystemNames(std::vector<std::string>& names) const
    {
        names.clear();
        names.reserve(m_SceneSystems.size());
        for (const auto& [name, system] : m_SceneSystems)
        {
            names.push_back(name);
        }
    }
}  // namespace gce