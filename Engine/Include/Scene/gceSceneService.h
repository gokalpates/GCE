#pragma once

#include <unordered_map>
#include <string>
#include <optional>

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

            Scene& CreateScene(const std::string& name);
            bool HasScene(const std::string& name);
            Scene& GetScene(const std::string& name);
            bool DestroyScene(const std::string& name);

            void SwitchScene(const std::string& name);
            Scene& GetActiveScene();

            bool IsSceneSwitchPending() const;
            bool IsSceneJustChanged() const;
            
        private:
            LoggerService& m_LoggerService;

            std::string m_ActiveSceneName;
            std::optional<std::string> m_PendingSceneName;
            bool m_IsSceneJustChanged;

            std::unordered_map<std::string, Scene> m_Scenes;
            SceneSerializer m_Serializer;
    };
}  // namespace gce