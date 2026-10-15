#pragma once

#include <string>
#include <vector>
#include <unordered_map>

#include "Core/gceISystem.h"
#include "Core/gceLoggerService.h"
#include "Core/gceSimulationStateService.h"
#include "Core/gceSystemEntry.h"

namespace gce
{
    class SystemService
    {
        public:
            SystemService(LoggerService& loggerService, SimulationStateService& simulationStateService);

            void AddApplicationSystem(std::unique_ptr<ISystem> system, SimulationState executionStates);
            void InitializeApplicationSystems();
            void UpdateApplicationSystems();
            void ShutdownApplicationSystems();

            void SetRenderSystem(std::unique_ptr<ISystem> system);
            void InitializeRenderSystem();
            void UpdateRenderSystem();
            void ShutdownRenderSystem();

            void AddSceneSystem(const std::string& name, std::unique_ptr<ISystem> system);
            bool HasSceneSystem(const std::string& name) const;
            ISystem& GetSceneSystem(const std::string& name);
            void GetSceneSystemNames(std::vector<std::string>& names) const;

        private:
            LoggerService& m_LoggerService;
            SimulationStateService& m_SimulationStateService;

            std::vector<SystemEntry> m_ApplicationSystems;
            std::unique_ptr<ISystem> m_RenderSystem;
            std::unordered_map<std::string, SystemEntry> m_SceneSystems;
    };
}  // namespace gce
