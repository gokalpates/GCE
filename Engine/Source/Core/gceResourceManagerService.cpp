#include "Core/gceResourceManagerService.h"

#include <fstream>

#include "Core/gceException.h"

namespace gce
{
    ResourceManagerService::ResourceManagerService(LoggerService& loggerService, GraphicsService& graphicsService)
        : m_LoggerService(loggerService),
          m_GraphicsService(graphicsService),
          m_BaseResourcePath(std::filesystem::current_path())
    {
    }

    void ResourceManagerService::Shutdown()
    {
        DestroyTextFiles();
        DestroyBinaryFiles();
        DestroyCpuImages();
        DestroyCpuMeshes();
        DestroyGpuImages();
        DestroyGpuMeshes();
        DestroyMaterials();
    }

    void ResourceManagerService::SetBaseResourcePath(const std::filesystem::path& baseResourcePath)
    {
        m_BaseResourcePath = std::filesystem::canonical(baseResourcePath);
        m_LoggerService.Info("The resource manager uses custom base resource path: {}", m_BaseResourcePath.string());
    }

    std::filesystem::path ResourceManagerService::GetBaseResourcePath() const
    {
        return m_BaseResourcePath;
    }

    std::filesystem::path ResourceManagerService::GetFullPath(const std::filesystem::path& relativePath) const
    {
        return (m_BaseResourcePath / relativePath).make_preferred();
    }

    TextFile& ResourceManagerService::LoadTextFile(const std::filesystem::path& relativePath)
    {
        const auto key = relativePath.string();

        if (HasTextFile(relativePath))
        {
            m_LoggerService.Warning("Text file {} already exists.", key);
            return m_TextFiles[key];
        }

        TextFile file;
        if (!file.LoadFromDisk(GetFullPath(relativePath)))
        {
            m_LoggerService.Error("Text file {} could not loaded.", key);
            GCE_THROW_EXCEPTION;
        }

        m_TextFiles[key] = std::move(file);
        return m_TextFiles[key];
    }

    BinaryFile& ResourceManagerService::LoadBinaryFile(const std::filesystem::path& relativePath)
    {
        const auto key = relativePath.string();

        if (HasBinaryFile(relativePath))
        {
            m_LoggerService.Warning("Binary file {} already exists.", key);
            return m_BinaryFiles[key];
        }

        BinaryFile file;
        if (!file.LoadFromDisk(GetFullPath(relativePath)))
        {
            m_LoggerService.Error("Binary file {} could not loaded.", key);
            GCE_THROW_EXCEPTION;
        }

        m_BinaryFiles[key] = std::move(file);
        return m_BinaryFiles[key];
    }

    CpuImage& ResourceManagerService::LoadCpuImage(const std::filesystem::path& relativePath,
                                                   bool flipVertically,
                                                   int forcedChannelCount)
    {
        const auto key = relativePath.string();

        if (HasCpuImage(relativePath))
        {
            m_LoggerService.Warning("Cpu image with name '{}' already exist.", key);
            return m_CpuImages[key];
        }

        CpuImage image;
        image.LoadFromDisk(GetFullPath(relativePath), flipVertically, forcedChannelCount);

        m_CpuImages[key] = std::move(image);
        return m_CpuImages[key];
    }

    CpuImage& ResourceManagerService::CreateCpuImage(const std::string& name,
                                                     int width,
                                                     int height,
                                                     int numberOfChannels,
                                                     int channelSizeInBytes)
    {
        if (HasCpuImage(name))
        {
            m_LoggerService.Warning("Cpu image with name '{}' already exist.", name);
            return m_CpuImages[name];
        }

        CpuImage image(width, height, numberOfChannels, channelSizeInBytes);

        m_CpuImages[name] = std::move(image);
        return m_CpuImages[name];
    }

    CpuMesh& ResourceManagerService::CreateCpuMesh(const std::string& name)
    {
        if (HasCpuMesh(name))
        {
            m_LoggerService.Warning("Cpu mesh with name '{}' already exist.", name);
            return m_CpuMeshes[name];
        }

        CpuMesh mesh;

        m_CpuMeshes[name] = std::move(mesh);
        return m_CpuMeshes[name];
    }

    GpuImage& ResourceManagerService::CreateGpuImage(const std::string& name, const CpuImage& cpuImage, bool generateMipmaps)
    {
        if (HasGpuImage(name))
        {
            m_LoggerService.Warning("Gpu image with name '{}' already exist.", name);
            return m_GpuImages[name];
        }

        const std::string imageDebugName = "Image_" + name;
        const std::string imageViewDebugName = "Image_" + name;
        const std::string stagingBufferDebugName = "Image_" + name;

        GpuImage gpuImage = m_GraphicsService.CreateSampledGpuImage(cpuImage, generateMipmaps, imageDebugName,
                                                                    imageViewDebugName, stagingBufferDebugName);

        m_GpuImages[name] = gpuImage;
        return m_GpuImages[name];
    }

    GpuMesh& ResourceManagerService::CreateGpuMesh(const std::string& name, const CpuMesh& cpuMesh)
    {
        if (HasGpuMesh(name))
        {
            m_LoggerService.Warning("Gpu mesh with name '{}' already exist.", name);
            return m_GpuMeshes[name];
        }

        const std::string vertexBufferDebugName = "VertexBuffer_" + name;
        const std::string indexBufferDebugName = "IndexBuffer_" + name;
        const std::string stagingBufferDebugName = "StagingBuffer_" + name;

        GpuMesh gpuMesh;
        gpuMesh.m_VertexCount = cpuMesh.GetVertexCount();
        gpuMesh.m_IndexCount = cpuMesh.GetIndexCount();
        gpuMesh.m_VertexBuffer =
            m_GraphicsService.CreateVertexBuffer(cpuMesh.GetVertices(), vertexBufferDebugName, stagingBufferDebugName);
        gpuMesh.m_IndexBuffer =
            m_GraphicsService.CreateIndexBuffer(cpuMesh.GetIndices(), indexBufferDebugName, stagingBufferDebugName);

        m_GpuMeshes[name] = gpuMesh;
        return m_GpuMeshes[name];
    }

    Material& ResourceManagerService::CreateMaterial(const std::string& name)
    {
        if (HasMaterial(name))
        {
            m_LoggerService.Warning("Material with name '{}' already exist.", name);
            return m_Materials[name];
        }

        Material material;

        m_Materials[name] = std::move(material);
        return m_Materials[name];
    }

    Material& ResourceManagerService::CreateMaterial(const std::string& name, const Material& material)
    {
        if (HasMaterial(name))
        {
            m_LoggerService.Warning("Material with name '{}' already exist.", name);
            return m_Materials[name];
        }

        m_Materials[name] = material;
        return m_Materials[name];
    }

    bool ResourceManagerService::HasTextFile(const std::filesystem::path& relativePath)
    {
        return m_TextFiles.find(relativePath.string()) != m_TextFiles.end();
    }

    bool ResourceManagerService::HasBinaryFile(const std::filesystem::path& relativePath)
    {
        return m_BinaryFiles.find(relativePath.string()) != m_BinaryFiles.end();
    }

    bool ResourceManagerService::HasCpuImage(const std::filesystem::path& relativePath)
    {
        return m_CpuImages.find(relativePath.string()) != m_CpuImages.end();
    }

    bool ResourceManagerService::HasCpuImage(const std::string& name)
    {
        return m_CpuImages.find(name) != m_CpuImages.end();
    }

    bool ResourceManagerService::HasCpuMesh(const std::string& name)
    {
        return m_CpuMeshes.find(name) != m_CpuMeshes.end();
    }

    bool ResourceManagerService::HasGpuImage(const std::string& name)
    {
        return m_GpuImages.find(name) != m_GpuImages.end();
    }

    bool ResourceManagerService::HasGpuMesh(const std::string& name)
    {
        return m_GpuMeshes.find(name) != m_GpuMeshes.end();
    }

    bool ResourceManagerService::HasMaterial(const std::string& name)
    {
        return m_Materials.find(name) != m_Materials.end();
    }

    TextFile& ResourceManagerService::GetTextFile(const std::filesystem::path& relativePath)
    {
        if (!HasTextFile(relativePath))
        {
            m_LoggerService.Error("Could not find text file named: {}", relativePath.string());
            GCE_THROW_EXCEPTION;
        }
        return m_TextFiles[relativePath.string()];
    }

    BinaryFile& ResourceManagerService::GetBinaryFile(const std::filesystem::path& relativePath)
    {
        if (!HasBinaryFile(relativePath))
        {
            m_LoggerService.Error("Could not find binary file named: {}", relativePath.string());
            GCE_THROW_EXCEPTION;
        }
        return m_BinaryFiles[relativePath.string()];
    }

    CpuImage& ResourceManagerService::GetCpuImage(const std::filesystem::path& relativePath)
    {
        if (!HasCpuImage(relativePath))
        {
            m_LoggerService.Error("Cpu image '{}' not found.", relativePath.string());
            GCE_THROW_EXCEPTION;
        }
        return m_CpuImages[relativePath.string()];
    }

    CpuImage& ResourceManagerService::GetCpuImage(const std::string& name)
    {
        if (!HasCpuImage(name))
        {
            m_LoggerService.Error("Cpu image '{}' not found.", name);
            GCE_THROW_EXCEPTION;
        }
        return m_CpuImages[name];
    }

    CpuMesh& ResourceManagerService::GetCpuMesh(const std::string& name)
    {
        if (!HasCpuMesh(name))
        {
            m_LoggerService.Error("Cpu mesh '{}' not found.", name);
            GCE_THROW_EXCEPTION;
        }
        return m_CpuMeshes[name];
    }

    GpuImage& ResourceManagerService::GetGpuImage(const std::string& name)
    {
        if (!HasGpuImage(name))
        {
            m_LoggerService.Error("Gpu image '{}' not found.", name);
            GCE_THROW_EXCEPTION;
        }
        return m_GpuImages[name];
    }

    GpuMesh& ResourceManagerService::GetGpuMesh(const std::string& name)
    {
        if (!HasGpuMesh(name))
        {
            m_LoggerService.Error("Gpu mesh '{}' not found.", name);
            GCE_THROW_EXCEPTION;
        }
        return m_GpuMeshes[name];
    }

    Material& ResourceManagerService::GetMaterial(const std::string& name)
    {
        if (!HasMaterial(name))
        {
            m_LoggerService.Error("Material '{}' not found.", name);
            GCE_THROW_EXCEPTION;
        }
        return m_Materials[name];
    }

    void ResourceManagerService::GetGpuImageNames(std::vector<std::string>& names)
    {
        names.clear();
        names.reserve(m_GpuImages.size());
        for (const auto& [name, mesh] : m_GpuImages)
        {
            names.push_back(name);
        }
    }

    void ResourceManagerService::GetGpuMeshNames(std::vector<std::string>& names)
    {
        names.clear();
        names.reserve(m_GpuMeshes.size());
        for (const auto& [name, mesh] : m_GpuMeshes)
        {
            names.push_back(name);
        }
    }

    void ResourceManagerService::GetMaterialNames(std::vector<std::string>& names)
    {
        names.clear();
        names.reserve(m_Materials.size());
        for (const auto& [name, material] : m_Materials)
        {
            names.push_back(name);
        }
    }

    bool ResourceManagerService::DestroyTextFile(const std::filesystem::path& relativePath)
    {
        if (HasTextFile(relativePath))
        {
            m_TextFiles.erase(relativePath.string());
            return true;
        }
        m_LoggerService.Warning("Text file {} not found for deletion.", relativePath.string());
        return false;
    }

    void ResourceManagerService::DestroyTextFiles()
    {
        m_TextFiles.clear();
    }

    bool ResourceManagerService::DestroyBinaryFile(const std::filesystem::path& relativePath)
    {
        if (HasBinaryFile(relativePath))
        {
            m_BinaryFiles.erase(relativePath.string());
            return true;
        }
        m_LoggerService.Warning("Binary file {} not found for deletion.", relativePath.string());
        return false;
    }

    void ResourceManagerService::DestroyBinaryFiles()
    {
        m_BinaryFiles.clear();
    }

    bool ResourceManagerService::DestroyCpuImage(const std::filesystem::path& relativePath)
    {
        if (HasCpuImage(relativePath))
        {
            m_CpuImages.erase(relativePath.string());
            return true;
        }

        m_LoggerService.Warning("Cpu image '{}' not found for deletion.", relativePath.string());
        return false;
    }

    bool ResourceManagerService::DestroyCpuImage(const std::string& name)
    {
        if (HasCpuImage(name))
        {
            m_CpuImages.erase(name);
            return true;
        }

        m_LoggerService.Warning("Cpu image '{}' not found for deletion.", name);
        return false;
    }

    void ResourceManagerService::DestroyCpuImages()
    {
        m_CpuImages.clear();
    }

    bool ResourceManagerService::DestroyCpuMesh(const std::string& name)
    {
        if (HasCpuMesh(name))
        {
            m_CpuMeshes.erase(name);
            return true;
        }

        m_LoggerService.Warning("Cpu mesh '{}' not found for deletion.", name);
        return false;
    }

    void ResourceManagerService::DestroyCpuMeshes()
    {
        m_CpuMeshes.clear();
    }

    bool ResourceManagerService::DestroyGpuImage(const std::string& name)
    {
        if (HasGpuImage(name))
        {
            GpuImage& gpuImage = GetGpuImage(name);
            m_GraphicsService.QueueImageDeletion(gpuImage);

            m_GpuImages.erase(name);
            return true;
        }

        m_LoggerService.Warning("Gpu image '{}' not found for deletion.", name);
        return false;
    }

    void ResourceManagerService::DestroyGpuImages()
    {
        for (auto& gpuImage : m_GpuImages)
        {
            m_GraphicsService.QueueImageDeletion(gpuImage.second);
        }

        m_GpuImages.clear();
    }

    bool ResourceManagerService::DestroyGpuMesh(const std::string& name)
    {
        if (HasGpuMesh(name))
        {
            GpuMesh& gpuMesh = GetGpuMesh(name);
            m_GraphicsService.QueueBufferDeletion(gpuMesh.m_IndexBuffer);
            m_GraphicsService.QueueBufferDeletion(gpuMesh.m_VertexBuffer);

            m_GpuMeshes.erase(name);
            return true;
        }

        m_LoggerService.Warning("Gpu mesh '{}' not found for deletion.", name);
        return false;
    }

    void ResourceManagerService::DestroyGpuMeshes()
    {
        for (auto& gpuMesh : m_GpuMeshes)
        {
            m_GraphicsService.QueueBufferDeletion(gpuMesh.second.m_IndexBuffer);
            m_GraphicsService.QueueBufferDeletion(gpuMesh.second.m_VertexBuffer);
        }

        m_GpuMeshes.clear();
    }

    bool ResourceManagerService::DestroyMaterial(const std::string& name)
    {
        if (HasMaterial(name))
        {
            m_Materials.erase(name);
            return true;
        }

        m_LoggerService.Warning("Material '{}' not found for deletion.", name);
        return false;
    }

    void ResourceManagerService::DestroyMaterials()
    {
        m_Materials.clear();
    }
}  // namespace gce