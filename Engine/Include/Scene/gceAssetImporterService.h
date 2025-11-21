#pragma once

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Core/gcePathService.h"
#include "Core/gceLoggerService.h"
#include "Core/gceResourceManagerService.h"
#include "Rendering/gceShadingModel.h"
#include "Scene/gceSceneService.h"
#include "Scene/gceAssetLoadMode.h"

namespace gce
{
    class AssetImporterService
    {
        public:
            AssetImporterService(LoggerService& loggerService,
                                 ResourceManagerService& resourceManagerService,
                                 SceneService& sceneService,
                                 GraphicsService& graphicsService,
                                 PathService& pathService);

            void Initialize();

            entt::entity LoadModelFromFile(const std::filesystem::path& path, AssetLoadMode mode);

        private:
            void LoadSceneResources();

            //Model loading related functions.
            void LoadMeshes(const std::filesystem::path& path, const aiScene* scene);
            std::string GenerateResourceNameForMesh(const std::filesystem::path& path, const aiMesh* mesh, uint32_t meshIndex);
            void LoadMaterials(const std::filesystem::path& path, const aiScene* scene);
            std::string GenerateResourceNameForMaterial(const std::filesystem::path& path,
                                                        const aiMaterial* material,
                                                        uint32_t materialIndex);
            ShadingModel InferShadingModelForMaterial(const Material& material);
            void LoadTextures();
            entt::entity ProcessNode(const std::filesystem::path& path,
                                     Scene& activeScene,
                                     entt::registry& registry,
                                     const aiScene* scene,
                                     const aiNode* node,
                                     entt::entity parent);

            LoggerService& m_LoggerService;
            ResourceManagerService& m_ResourceManagerService;
            SceneService& m_SceneService;
            GraphicsService& m_GraphicsService;
            PathService& m_PathService;

            std::vector<ShadingModel> m_ShadingModels;
            std::unordered_set<std::filesystem::path> m_TexturePaths;
    };
}  // namespace gce