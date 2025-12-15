#pragma once

#include <string>
#include <memory>
#include <unordered_map>
#include <optional>

#include "Core/gceLoggerService.h"
#include "Core/gceISystem.h"

namespace gce
{
    class SceneSystemService
    {
        public:
            SceneSystemService(LoggerService& loggerService);

            void RunOnSceneInitialize(const std::optional<std::string>& name);
            void RunOnSceneUpdate(const std::optional<std::string>& name);
            void RunOnSceneShutdown(const std::optional<std::string>& name);

            void AddSystem(const std::string& name, std::unique_ptr<ISystem> system);
            bool HasSystem(const std::string& name);
            void GetSystemNames(std::vector<std::string>& names);

        private:
            LoggerService& m_LoggerService;

            std::unordered_map<std::string, std::unique_ptr<ISystem>> m_Systems;
    };
}  // namespace gce