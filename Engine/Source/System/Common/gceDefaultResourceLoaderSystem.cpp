#include "System/Common/gceDefaultResourceLoaderSystem.h"

#include "Core/gceMaterialKeys.h"

namespace gce
{
    DefaultResourceLoaderSystem::DefaultResourceLoaderSystem(Services& services)
        : m_GraphicsService(services.GetGraphicsService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_PathService(services.GetPathService())
    {
    }

    DefaultResourceLoaderSystem::~DefaultResourceLoaderSystem()
    {
    }

    void DefaultResourceLoaderSystem::Initialize()
    {
        LoadDefaultTexture();
        CreateDefaultMaterial();

        CreateDefaultMeshes();
    }

    void DefaultResourceLoaderSystem::Update()
    {
    }

    void DefaultResourceLoaderSystem::Shutdown()
    {
    }

    void DefaultResourceLoaderSystem::LoadDefaultTexture()
    {
        auto defaultEngineTextureRelativePath = "EngineAsset/Texture/Default.png";

        Resource<CpuImage> defaultTexture(defaultEngineTextureRelativePath);
        defaultTexture->LoadFromDisk(m_PathService.Resolve(defaultEngineTextureRelativePath), true, true);

        auto& gpuImage = m_ResourceManagerService.CreateGpuImage("Engine_DefaultTexture", defaultTexture);
        m_GraphicsService.UpdateImageBindlessDescriptorSet(gpuImage.Get());
    }

    void DefaultResourceLoaderSystem::CreateDefaultMaterial()
    {
        auto& defaultMaterial = m_ResourceManagerService.CreateMaterial("Engine_DefaultMaterial");

        defaultMaterial->SetTexture(MaterialKeys::BaseColorMap, "Engine_DefaultTexture");

        constexpr glm::vec4 magenta = glm::vec4(1.f, 0.f, 1.f, 1.f);
        defaultMaterial->SetProperty(MaterialKeys::BaseColorValue, magenta);
    }

    void DefaultResourceLoaderSystem::CreateDefaultMeshes()
    {
        CreateCubeMesh();
    }

    void DefaultResourceLoaderSystem::CreateCubeMesh()
    {
        const float halfWidth = 0.5f;

        std::vector<float> vertices = {
            // Front face
            halfWidth, halfWidth, halfWidth, 0.f, 0.f, 0.f, 1.0f, 0.0f,    // top right
            halfWidth, -halfWidth, halfWidth, 0.f, 0.f, 0.f, 1.0f, 1.0f,   // bottom right
            -halfWidth, -halfWidth, halfWidth, 0.f, 0.f, 0.f, 0.0f, 1.0f,  // bottom left
            -halfWidth, halfWidth, halfWidth, 0.f, 0.f, 0.f, 0.0f, 0.0f,   // top left

            // Back face
            -halfWidth, halfWidth, -halfWidth, 0.f, 0.f, 0.f, 1.0f, 0.0f,   // top right
            -halfWidth, -halfWidth, -halfWidth, 0.f, 0.f, 0.f, 1.0f, 1.0f,  // bottom right
            halfWidth, -halfWidth, -halfWidth, 0.f, 0.f, 0.f, 0.0f, 1.0f,   // bottom left
            halfWidth, halfWidth, -halfWidth, 0.f, 0.f, 0.f, 0.0f, 0.0f,    // top left

            // Left face
            -halfWidth, halfWidth, halfWidth, 0.f, 0.f, 0.f, 1.0f, 0.0f,    // top right
            -halfWidth, -halfWidth, halfWidth, 0.f, 0.f, 0.f, 1.0f, 1.0f,   // bottom right
            -halfWidth, -halfWidth, -halfWidth, 0.f, 0.f, 0.f, 0.0f, 1.0f,  // bottom left
            -halfWidth, halfWidth, -halfWidth, 0.f, 0.f, 0.f, 0.0f, 0.0f,   // top left

            // Right face
            halfWidth, halfWidth, -halfWidth, 0.f, 0.f, 0.f, 1.0f, 0.0f,   // top right
            halfWidth, -halfWidth, -halfWidth, 0.f, 0.f, 0.f, 1.0f, 1.0f,  // bottom right
            halfWidth, -halfWidth, halfWidth, 0.f, 0.f, 0.f, 0.0f, 1.0f,   // bottom left
            halfWidth, halfWidth, halfWidth, 0.f, 0.f, 0.f, 0.0f, 0.0f,    // top left

            // Top face
            -halfWidth, halfWidth, -halfWidth, 0.f, 0.f, 0.f, 0.0f, 0.0f,  // top left
            -halfWidth, halfWidth, halfWidth, 0.f, 0.f, 0.f, 0.0f, 1.0f,   // bottom left
            halfWidth, halfWidth, halfWidth, 0.f, 0.f, 0.f, 1.0f, 1.0f,    // bottom right
            halfWidth, halfWidth, -halfWidth, 0.f, 0.f, 0.f, 1.0f, 0.0f,   // top right

            // Bottom face
            -halfWidth, -halfWidth, halfWidth, 0.f, 0.f, 0.f, 0.0f, 0.0f,   // top left
            -halfWidth, -halfWidth, -halfWidth, 0.f, 0.f, 0.f, 0.0f, 1.0f,  // bottom left
            halfWidth, -halfWidth, -halfWidth, 0.f, 0.f, 0.f, 1.0f, 1.0f,   // bottom right
            halfWidth, -halfWidth, halfWidth, 0.f, 0.f, 0.f, 1.0f, 0.0f     // top right
        };

        std::vector<uint32_t> indices = {0,  2,  1,  2,  0,  3,  4,  6,  5,  6,  4,  7,  8,  10, 9,  10, 8,  11,
                                         12, 14, 13, 14, 12, 15, 16, 17, 18, 18, 19, 16, 20, 21, 22, 22, 23, 20};

        Resource<CpuMesh> cubeMesh;
        cubeMesh->SetVertexStrideInBytes(5 * sizeof(float));
        cubeMesh->SetVertices(vertices);
        cubeMesh->SetIndices(indices);

        m_ResourceManagerService.CreateGpuMesh("Engine_CubeMesh", cubeMesh);
    }
}  // namespace gce