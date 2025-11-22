#pragma once

#include <unordered_map>
#include <memory>
#include <optional>
#include <vector>

#include "Core/gceResource.h"
#include "Core/gcePathService.h"
#include "Core/gceLoggerService.h"
#include "Scene/gceScene.h"
#include "Scene/gceSceneSerializer.h"

namespace gce
{
    class SceneService
    {
        public:
            SceneService(PathService& pathService, LoggerService& loggerService);

            void Initialize();
            void Update();
            void Shutdown();

            void AddSceneChangeListener(const std::function<void()>& onSceneChange);
            void SetSceneSerializer(const SceneSerializer& serializer);

            Resource<Scene>& LoadScene(const std::filesystem::path& path);
            bool SaveScene(const std::string& name, const std::filesystem::path& path);

            Resource<Scene>& CreateScene(const std::string& name);
            bool HasScene(const std::filesystem::path& path);
            bool HasScene(const std::string& name);
            Resource<Scene>& GetScene(const std::string& name);
            void GetSceneNames(std::vector<std::string>& names);
            bool DestroyScene(const std::string& name);

            Scene& GetActiveScene();
            const std::string& GetActiveSceneName() const;

            void ScheduleSceneSwitch(const std::string& name);

        private:
            void PerformSceneSwitch();

            PathService& m_PathService;
            LoggerService& m_LoggerService;

            SceneSerializer m_SceneSerializer;

            std::string m_ActiveSceneName;
            std::optional<std::string> m_PendingSceneName;

            std::unordered_map<std::string, Resource<Scene>> m_Scenes;
            std::vector<std::function<void()>> m_Listeners;
    };
}  // namespace gce