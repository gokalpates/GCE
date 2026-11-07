#pragma once

#include <unordered_map>
#include <memory>
#include <optional>
#include <vector>
#include <functional>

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
            void Shutdown();

            bool ShouldSceneChange();
            void PerformSceneSwitch();

            void AddSceneSwitchHooks(std::function<void(const std::string&)> onSceneEnter,
                                     std::function<void(const std::string&)> onSceneExit);

            void SetSceneSerializer(const SceneSerializer& serializer);
            const SceneSerializer& GetSceneSerializer() const;
            Resource<Scene>& LoadScene(const std::filesystem::path& path);
            bool SaveScene(const std::string& id, const std::filesystem::path& path);

            Resource<Scene>& CreateScene(const std::string& id);
            bool HasScene(const std::filesystem::path& id);
            bool HasScene(const std::string& id);
            Resource<Scene>& GetScene(const std::string& id);
            void GetSceneIDs(std::vector<std::string>& ids);
            bool DestroyScene(const std::string& id);

            Scene& GetActiveScene();
            const std::string& GetActiveSceneID() const;

            void ScheduleSceneSwitch(const std::string& id);
            void CancelSceneSwitch();

        private:
            PathService& m_PathService;
            LoggerService& m_LoggerService;

            SceneSerializer m_SceneSerializer;

            std::string m_ActiveSceneID;
            std::optional<std::string> m_PendingSceneID;

            std::unordered_map<std::string, Resource<Scene>> m_Scenes;
            std::vector<std::function<void(const std::string&)>> m_OnSceneEnters;
            std::vector<std::function<void(const std::string&)>> m_OnSceneExits;
    };
}  // namespace gce