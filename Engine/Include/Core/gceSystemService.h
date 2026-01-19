#pragma once

#include <string>
#include <memory>
#include <vector>
#include <unordered_map>

#include "Core/gceISystem.h"
#include "Core/gceLoggerService.h"

namespace gce
{
    class SystemService
    {
        public:
            SystemService(LoggerService& loggerService);

            void AddApplicationSystem(std::unique_ptr<ISystem> system);
            void InitializeApplicationSystems();
            void UpdateApplicationSystems();
            void ShutdownApplicationSystems();

            void AddSceneSystem(const std::string& name, std::unique_ptr<ISystem> system);
            bool HasSceneSystem(const std::string& name) const;
            ISystem& GetSceneSystem(const std::string& name);
            void GetSceneSystemNames(std::vector<std::string>& names) const;

        private:
            LoggerService& m_LoggerService;

            std::vector<std::unique_ptr<ISystem>> m_ApplicationSystems;
            std::unordered_map<std::string, std::unique_ptr<ISystem>> m_SceneSystems;
    };
}  // namespace gce
