#pragma once

#include <unordered_map>
#include <string>
#include <optional>
#include <vector>
#include <functional>

#include "Core/gceLoggerService.h"
#include "Scene/gceScene.h"
#include "Scene/gceSceneSerializer.h"

namespace gce
{
    class SceneService
    {
        public:
            SceneService(LoggerService& loggerService);

            void Initialize();
            void Update();
            void Shutdown();

            void SetSceneSerializer(const SceneSerializer& serializer);
            void AddSceneChangeListener(const std::function<void()>& listener);

            Scene& CreateScene(const std::string& name);
            bool HasScene(const std::string& name);
            Scene& GetScene(const std::string& name);
            bool DestroyScene(const std::string& name);

            void SwitchScene(const std::string& name);
            Scene& GetActiveScene();

        private:
            LoggerService& m_LoggerService;

            std::string m_ActiveSceneName;
            std::optional<std::string> m_PendingSceneName;

            SceneSerializer m_Serializer;
            std::unordered_map<std::string, Scene> m_Scenes;
            std::vector<std::function<void()>> m_Listeners;
    };
}  // namespace gce