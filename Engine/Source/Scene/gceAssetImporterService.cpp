#include "Scene/gceAssetImporterService.h"

#include <unordered_set>

#include "Core/gceCoreUtilities.h"
#include "Core/gceMaterialKeys.h"
#include "Scene/Component/gceTransformComponent.h"
#include "Scene/Component/gceMeshComponent.h"
#include "Scene/Component/gceMaterialComponent.h"
#include "Scene/Component/gceRendererComponent.h"

namespace gce
{
    AssetImporterService::AssetImporterService(LoggerService& loggerService,
                                               ResourceManagerService& resourceManagerService,
                                               SceneService& sceneService,
                                               GraphicsService& graphicsService,
                                               PathService& pathService)
        : m_LoggerService(loggerService),
          m_ResourceManagerService(resourceManagerService),
          m_SceneService(sceneService),
          m_GraphicsService(graphicsService),
          m_PathService(pathService)
    {
    }

    void AssetImporterService::Initialize()
    {
        m_SceneService.AddSceneChangeListener([this]() { LoadSceneResources(); });
    }

    void AssetImporterService::LoadSceneResources()
    {
        std::unordered_set<std::filesystem::path> resources;

        auto& activeScene = m_SceneService.GetActiveScene();
        auto& registry = activeScene.GetRegistry();

        auto meshView = registry.view<MeshComponent>();
        for (const auto& entity : meshView)
        {
            const auto& meshComponent = meshView.get<MeshComponent>(entity);

            for (auto& mesh : meshComponent.m_Meshes)
            {
                if (mesh.m_Source)
                {
                    resources.insert(*mesh.m_Source);
                }
            }
        }

        auto materialView = registry.view<MaterialComponent>();
        for (const auto& entity : materialView)
        {
            const auto& materialComponent = materialView.get<MaterialComponent>(entity);

            for (const auto& material : materialComponent.m_Materials)
            {
                if (material.m_Source)
                {
                    resources.insert(*material.m_Source);
                }
            }
        }

        for (const auto& resource : resources)
        {
            LoadModelFromFile(m_PathService.Resolve(resource), AssetLoadMode::Resources);
        }
    }

    entt::entity AssetImporterService::LoadModelFromFile(const std::filesystem::path& path, AssetLoadMode mode)
    {
        constexpr uint32_t loadingFlags = aiProcess_JoinIdenticalVertices | aiProcess_Triangulate | aiProcess_GenSmoothNormals |
                                          aiProcess_ImproveCacheLocality;

        Assimp::Importer importer;
        const aiScene* scene = importer.ReadFile(path.string(), loadingFlags);
        if ((scene == nullptr) || (scene->mRootNode == nullptr) || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE))
        {
            m_LoggerService.Error("Model file {} could not be loaded. Error was: {}.", path.string(),
                                  importer.GetErrorString());
            return entt::null;
        }

        LoadMeshes(path, scene);
        LoadMaterials(path, scene);
        LoadTextures();

        if (mode == AssetLoadMode::ResourcesAndEntities)
        {
            auto& activeScene = m_SceneService.GetActiveScene();
            auto& registry = activeScene.GetRegistry();

            return ProcessNode(path, activeScene, registry, scene, scene->mRootNode, entt::null);
        }

        return entt::null;
    }

    void AssetImporterService::LoadMeshes(const std::filesystem::path& path, const aiScene* scene)
    {
        constexpr uint32_t vertexStrideInBytes = 32u;
        constexpr uint32_t floatSizeInBytes = 4u;
        constexpr uint32_t indexCountPerFace = 3u;

        for (uint32_t i = 0; i < scene->mNumMeshes; i++)
        {
            const aiMesh* aiMesh = scene->mMeshes[i];

            auto meshResourceName = GenerateResourceNameForMesh(path, aiMesh, i);

            Resource<CpuMesh> cpuMesh(m_PathService.GetPathRelativeToProjectDirectory(path).value());
            cpuMesh->SetVertexStrideInBytes(vertexStrideInBytes);

            std::vector<float> vertices;
            std::vector<uint32_t> indices;

            vertices.reserve(aiMesh->mNumVertices * (vertexStrideInBytes / floatSizeInBytes));
            indices.reserve(aiMesh->mNumFaces * indexCountPerFace);

            for (uint32_t j = 0; j < aiMesh->mNumVertices; j++)
            {
                const auto& position = aiMesh->mVertices[j];

                vertices.push_back(position.x);
                vertices.push_back(position.y);
                vertices.push_back(position.z);

                if (aiMesh->HasNormals())
                {
                    const auto& normal = aiMesh->mNormals[j];

                    vertices.push_back(normal.x);
                    vertices.push_back(normal.y);
                    vertices.push_back(normal.z);
                }
                else
                {
                    vertices.push_back(0.f);
                    vertices.push_back(0.f);
                    vertices.push_back(0.f);
                }

                if (aiMesh->HasTextureCoords(0u))
                {
                    const auto& textureCoordinates = aiMesh->mTextureCoords[0][j];

                    vertices.push_back(textureCoordinates.x);
                    vertices.push_back(textureCoordinates.y);
                }
                else
                {
                    vertices.push_back(0.f);
                    vertices.push_back(0.f);
                }
            }

            for (uint32_t j = 0; j < aiMesh->mNumFaces; j++)
            {
                const auto& face = aiMesh->mFaces[j];

                indices.push_back(face.mIndices[0u]);
                indices.push_back(face.mIndices[1u]);
                indices.push_back(face.mIndices[2u]);
            }

            cpuMesh->SetVertices(vertices);
            cpuMesh->SetIndices(indices);

            m_ResourceManagerService.CreateGpuMesh(meshResourceName, cpuMesh);
        }
    }

    std::string AssetImporterService::GenerateResourceNameForMesh(const std::filesystem::path& path,
                                                                  const aiMesh* mesh,
                                                                  uint32_t meshIndex)
    {
        return m_PathService.GetPathRelativeToProjectDirectory(path).value().string() + "::" + mesh->mName.C_Str() + "_" +
               std::to_string(meshIndex);
    }

    void AssetImporterService::LoadMaterials(const std::filesystem::path& path, const aiScene* scene)
    {
        m_TexturePaths.clear();

        m_ShadingModels.clear();
        m_ShadingModels.resize(scene->mNumMaterials, ShadingModel::None);

        for (uint32_t i = 0; i < scene->mNumMaterials; i++)
        {
            const aiMaterial* aiMaterial = scene->mMaterials[i];
            if (aiMaterial->GetName().length <= 0u)
            {
                continue;
            }

            Resource<Material> material(m_PathService.GetPathRelativeToProjectDirectory(path).value());

            aiString aiPath;
            if (aiMaterial->GetTexture(aiTextureType_BASE_COLOR, 0, &aiPath) == aiReturn_SUCCESS ||
                aiMaterial->GetTexture(aiTextureType_DIFFUSE, 0, &aiPath) == aiReturn_SUCCESS)
            {
                auto texturePath = path.parent_path() / aiPath.C_Str();
                m_TexturePaths.emplace(texturePath);

                material->SetTexture(MaterialKeys::BaseColorMap,
                                     m_PathService.GetPathRelativeToProjectDirectory(texturePath).value().string());
            }

            aiColor4D baseColor;
            if (aiMaterial->Get(AI_MATKEY_BASE_COLOR, baseColor) == aiReturn_SUCCESS ||
                aiMaterial->Get(AI_MATKEY_COLOR_DIFFUSE, baseColor) == aiReturn_SUCCESS)
            {
                material->SetProperty(MaterialKeys::BaseColorValue, core::utils::ToGlmVec4(baseColor));
            }

            if (!material->Empty())
            {
                m_ShadingModels[i] = InferShadingModelForMaterial(material.Get());

                auto materialResourceName = GenerateResourceNameForMaterial(path, aiMaterial, i);
                m_ResourceManagerService.CreateMaterial(materialResourceName, material);
            }
        }
    }

    std::string AssetImporterService::GenerateResourceNameForMaterial(const std::filesystem::path& path,
                                                                      const aiMaterial* material,
                                                                      uint32_t materialIndex)
    {
        return m_PathService.GetPathRelativeToProjectDirectory(path).value().string() + "::" + material->GetName().C_Str() +
               "_" + std::to_string(materialIndex);
    }

    ShadingModel AssetImporterService::InferShadingModelForMaterial(const Material& material)
    {
        if (material.Has(MaterialKeys::BaseColorMap))
        {
            return ShadingModel::UnlitTextured;
        }
        else if (material.Has(MaterialKeys::BaseColorValue))
        {
            return ShadingModel::UnlitColored;
        }
        return ShadingModel::None;
    }

    void AssetImporterService::LoadTextures()
    {
        for (auto& texturePath : m_TexturePaths)
        {
            auto relativePath = m_PathService.GetPathRelativeToProjectDirectory(texturePath);
            auto relativePathString = relativePath.value().string();

            if (m_ResourceManagerService.HasGpuImage(relativePathString))
            {
                m_LoggerService.Warning("Gpu image '{}' already exist.", relativePathString);
                continue;
            }

            Resource<CpuImage> cpuImage(relativePath.value());
            cpuImage->LoadFromDisk(texturePath, true, 4);

            auto& gpuImage = m_ResourceManagerService.CreateGpuImage(relativePathString, cpuImage, true);
            m_GraphicsService.UpdateImageBindlessDescriptorSet(gpuImage.Get());
        }
    }

    entt::entity AssetImporterService::ProcessNode(const std::filesystem::path& path,
                                                   Scene& activeScene,
                                                   entt::registry& registry,
                                                   const aiScene* scene,
                                                   const aiNode* node,
                                                   entt::entity parent)
    {
        auto sourcePath = m_PathService.GetPathRelativeToProjectDirectory(path);

        std::string entityName = node->mName.C_Str();
        if (parent == entt::null)
        {
            entityName = path.filename().replace_extension().string();
        }

        entt::entity entity = activeScene.CreateEntity(entityName);

        aiVector3D position(0.f);
        aiVector3D rotation(0.f);
        aiVector3D scale(1.f);
        node->mTransformation.Decompose(scale, rotation, position);

        auto& transformComponent = registry.get<TransformComponent>(entity);
        transformComponent.m_LocalPosition = core::utils::ToGlmVec3(position);
        transformComponent.m_LocalRotation = glm::degrees(core::utils::ToGlmVec3(rotation));
        transformComponent.m_LocalScale = core::utils::ToGlmVec3(scale);

        activeScene.SetParentEntity(entity, parent);

        if (node->mNumMeshes > 0u)
        {
            registry.emplace<MeshComponent>(entity, node->mNumMeshes);
            registry.emplace<MaterialComponent>(entity, node->mNumMeshes);
            registry.emplace<RendererComponent>(entity, node->mNumMeshes);
        }

        for (uint32_t i = 0; i < node->mNumMeshes; i++)
        {
            const aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            auto& meshComponent = registry.get<MeshComponent>(entity);
            meshComponent.m_Meshes[i].m_Name = GenerateResourceNameForMesh(path, mesh, node->mMeshes[i]);
            meshComponent.m_Meshes[i].m_Source = sourcePath;

            const aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
            auto& materialComponent = registry.get<MaterialComponent>(entity);
            auto& rendererComponent = registry.get<RendererComponent>(entity);

            if (material->GetName().length <= 0u)
            {
                materialComponent.m_Materials[i].m_Name = "Engine_DefaultMaterial";
                materialComponent.m_Materials[i].m_Source = sourcePath;
                rendererComponent.m_ShadingModels[i] = ShadingModel::UnlitTextured;
            }
            else
            {
                materialComponent.m_Materials[i].m_Name = GenerateResourceNameForMaterial(path, material, mesh->mMaterialIndex);
                materialComponent.m_Materials[i].m_Source = sourcePath;
                rendererComponent.m_ShadingModels[i] = m_ShadingModels[mesh->mMaterialIndex];
            }
        }

        for (uint32_t i = 0; i < node->mNumChildren; i++)
        {
            ProcessNode(path, activeScene, registry, scene, node->mChildren[i], entity);
        }

        return entity;
    }
}  // namespace gce