#pragma once

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Core/gceLoggerService.h"
#include "Core/gceResourceManagerService.h"
#include "Rendering/gceShadingModel.h"
#include "Scene/gceSceneService.h"

namespace gce
{
    class AssetImporterService
    {
        public:
            AssetImporterService(LoggerService& loggerService,
                                 ResourceManagerService& resourceManagerService,
                                 SceneService& sceneService,
                                 GraphicsService& graphicsService);

            entt::entity LoadModelFromFile(const std::filesystem::path& relativePath);

        private:
            void LoadMeshes(const std::filesystem::path& relativePath, const aiScene* scene);
            std::string GenerateResourceNameForMesh(const std::filesystem::path& relativePath,
                                                    const aiMesh* mesh,
                                                    uint32_t meshIndex);
            void LoadMaterials(const std::filesystem::path& relativePath, const aiScene* scene);
            std::string GenerateResourceNameForMaterial(const std::filesystem::path& relativePath,
                                                        const aiMaterial* material,
                                                        uint32_t materialIndex);
            ShadingModel InferShadingModelForMaterial(const Material& material);
            void LoadTextures();
            entt::entity ProcessNode(const std::filesystem::path& relativePath,
                                     Scene& activeScene,
                                     entt::registry& registry,
                                     const aiScene* scene,
                                     const aiNode* node,
                                     entt::entity parent);

            LoggerService& m_LoggerService;
            ResourceManagerService& m_ResourceManagerService;
            SceneService& m_SceneService;
            GraphicsService& m_GraphicsService;

            std::vector<ShadingModel> m_ShadingModels;
            std::unordered_set<std::filesystem::path> m_TexturePaths;
    };
}  // namespace gce