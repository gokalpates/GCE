#include "Core/gceResourceManagerService.h"

#include <fstream>

#include "Core/gceException.h"

namespace gce
{
    ResourceManagerService::ResourceManagerService(LoggerService& loggerService,
                                                   GraphicsService& graphicsService,
                                                   PathService& pathService)
        : m_LoggerService(loggerService), m_GraphicsService(graphicsService), m_PathService(pathService)
    {
    }

    void ResourceManagerService::Shutdown()
    {
        DestroyTextFiles();
        DestroyBinaryFiles();
        DestroyCpuImages();
        DestroyCpuMeshes();
        DestroyGpuImages();
        DestroyGpuBuffers();
        DestroyGpuMeshes();
        DestroyMaterials();
    }

    Resource<TextFile>& ResourceManagerService::LoadTextFile(const std::filesystem::path& path)
    {
        if (!m_PathService.IsInsideProjectDirectory(path))
        {
            m_LoggerService.Error("Text file '{}' is not under project directory.", path.generic_string());
            GCE_THROW_EXCEPTION;
        }

        const auto key = m_PathService.GetPathRelativeToProjectDirectory(path).value().generic_string();

        if (HasTextFile(key))
        {
            m_LoggerService.Warning("Text file '{}' already exists.", key);
            return m_TextFiles[key];
        }

        Resource<TextFile> file;
        if (!file->LoadFromDisk(path))
        {
            m_LoggerService.Error("Text file '{}' could not loaded.", key);
            GCE_THROW_EXCEPTION;
        }

        file.SetSource(key);

        m_TextFiles[key] = std::move(file);
        return m_TextFiles[key];
    }

    Resource<BinaryFile>& ResourceManagerService::LoadBinaryFile(const std::filesystem::path& path)
    {
        if (!m_PathService.IsInsideProjectDirectory(path))
        {
            m_LoggerService.Error("Binary file '{}' is not under project directory.", path.generic_string());
            GCE_THROW_EXCEPTION;
        }

        const auto key = m_PathService.GetPathRelativeToProjectDirectory(path).value().generic_string();

        if (HasBinaryFile(key))
        {
            m_LoggerService.Warning("Binary file '{}' already exists.", key);
            return m_BinaryFiles[key];
        }

        Resource<BinaryFile> file;
        if (!file->LoadFromDisk(path))
        {
            m_LoggerService.Error("Binary file '{}' could not loaded.", key);
            GCE_THROW_EXCEPTION;
        }

        file.SetSource(key);

        m_BinaryFiles[key] = std::move(file);
        return m_BinaryFiles[key];
    }

    Resource<CpuImage>& ResourceManagerService::LoadCpuImage(const std::filesystem::path& path,
                                                             bool flipVertically,
                                                             int forcedChannelCount)
    {
        if (!m_PathService.IsInsideProjectDirectory(path))
        {
            m_LoggerService.Error("Cpu image '{}' is not under project directory.", path.generic_string());
            GCE_THROW_EXCEPTION;
        }

        const auto key = m_PathService.GetPathRelativeToProjectDirectory(path).value().generic_string();

        if (HasCpuImage(key))
        {
            m_LoggerService.Warning("Cpu image with name '{}' already exist.", key);
            return m_CpuImages[key];
        }

        Resource<CpuImage> image;
        if (!image->LoadFromDisk(path, flipVertically, forcedChannelCount))
        {
            m_LoggerService.Error("Cpu image '{}' could not loaded.", key);
            GCE_THROW_EXCEPTION;
        }

        image.SetSource(key);

        m_CpuImages[key] = std::move(image);
        return m_CpuImages[key];
    }

    Resource<CpuImage>& ResourceManagerService::CreateCpuImage(const std::string& name,
                                                               glm::ivec2 size,
                                                               PixelFormat pixelFormat)
    {
        if (HasCpuImage(name))
        {
            m_LoggerService.Warning("Cpu image with name '{}' already exist.", name);
            return m_CpuImages[name];
        }

        Resource<CpuImage> image;
        if (!image->Create(size, pixelFormat))
        {
            m_LoggerService.Error("Cpu image with name '{}' could not created.", name);
        }

        m_CpuImages[name] = std::move(image);
        return m_CpuImages[name];
    }

    Resource<CpuMesh>& ResourceManagerService::CreateCpuMesh(const std::string& name)
    {
        if (HasCpuMesh(name))
        {
            m_LoggerService.Warning("Cpu mesh with name '{}' already exist.", name);
            return m_CpuMeshes[name];
        }

        return m_CpuMeshes[name];
    }

    Resource<GpuImage>& ResourceManagerService::CreateGpuImage(const std::string& name,
                                                               const Resource<CpuImage>& cpuImage,
                                                               bool generateMipmaps)
    {
        if (HasGpuImage(name))
        {
            m_LoggerService.Warning("Gpu image with name '{}' already exist.", name);
            return m_GpuImages[name];
        }

        const std::string imageDebugName = "Image_" + name;
        const std::string imageViewDebugName = "Image_" + name;
        const std::string stagingBufferDebugName = "Image_" + name;

        Resource<GpuImage> gpuImage;
        *gpuImage = m_GraphicsService.CreateSampledGpuImage(*cpuImage, generateMipmaps, imageDebugName, imageViewDebugName,
                                                            stagingBufferDebugName);
        gpuImage.SetSource(cpuImage.GetSource());

        m_GpuImages[name] = gpuImage;
        return m_GpuImages[name];
    }

    Resource<GpuBuffer>& ResourceManagerService::CreateGpuBuffer(const std::string& name, const Resource<GpuBuffer>& gpuBuffer)
    {
        if (HasGpuBuffer(name))
        {
            m_LoggerService.Warning("Gpu buffer with name '{}' already exist.", name);
            return m_GpuBuffers[name];
        }

        m_GpuBuffers[name] = gpuBuffer;
        return m_GpuBuffers[name];
    }

    Resource<GpuMesh>& ResourceManagerService::CreateGpuMesh(const std::string& name, const Resource<CpuMesh>& cpuMesh)
    {
        if (HasGpuMesh(name))
        {
            m_LoggerService.Warning("Gpu mesh with name '{}' already exist.", name);
            return m_GpuMeshes[name];
        }

        const std::string vertexBufferDebugName = "VertexBuffer_" + name;
        const std::string indexBufferDebugName = "IndexBuffer_" + name;
        const std::string stagingBufferDebugName = "StagingBuffer_" + name;

        Resource<GpuMesh> gpuMesh;
        gpuMesh->m_VertexCount = cpuMesh->GetVertexCount();
        gpuMesh->m_IndexCount = cpuMesh->GetIndexCount();
        gpuMesh->m_VertexBuffer =
            m_GraphicsService.CreateVertexBuffer(cpuMesh->GetVertices(), vertexBufferDebugName, stagingBufferDebugName);
        gpuMesh->m_IndexBuffer =
            m_GraphicsService.CreateIndexBuffer(cpuMesh->GetIndices(), indexBufferDebugName, stagingBufferDebugName);
        gpuMesh.SetSource(cpuMesh.GetSource());

        m_GpuMeshes[name] = gpuMesh;
        return m_GpuMeshes[name];
    }

    Resource<Material>& ResourceManagerService::CreateMaterial(const std::string& name)
    {
        if (HasMaterial(name))
        {
            m_LoggerService.Warning("Material with name '{}' already exist.", name);
            return m_Materials[name];
        }

        return m_Materials[name];
    }

    Resource<Material>& ResourceManagerService::CreateMaterial(const std::string& name, const Resource<Material>& material)
    {
        if (HasMaterial(name))
        {
            m_LoggerService.Warning("Material with name '{}' already exist.", name);
            return m_Materials[name];
        }

        m_Materials[name] = material;
        return m_Materials[name];
    }

    bool ResourceManagerService::HasTextFile(const std::filesystem::path& path)
    {
        return m_TextFiles.find(path.generic_string()) != m_TextFiles.end();
    }

    bool ResourceManagerService::HasBinaryFile(const std::filesystem::path& path)
    {
        return m_BinaryFiles.find(path.generic_string()) != m_BinaryFiles.end();
    }

    bool ResourceManagerService::HasCpuImage(const std::filesystem::path& path)
    {
        return m_CpuImages.find(path.generic_string()) != m_CpuImages.end();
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

    bool ResourceManagerService::HasGpuBuffer(const std::string& name)
    {
        return m_GpuBuffers.find(name) != m_GpuBuffers.end();
    }

    bool ResourceManagerService::HasGpuMesh(const std::string& name)
    {
        return m_GpuMeshes.find(name) != m_GpuMeshes.end();
    }

    bool ResourceManagerService::HasMaterial(const std::string& name)
    {
        return m_Materials.find(name) != m_Materials.end();
    }

    Resource<TextFile>& ResourceManagerService::GetTextFile(const std::filesystem::path& path)
    {
        if (!HasTextFile(path))
        {
            m_LoggerService.Error("Could not find text file: {}", path.generic_string());
            GCE_THROW_EXCEPTION;
        }
        return m_TextFiles[path.generic_string()];
    }

    Resource<BinaryFile>& ResourceManagerService::GetBinaryFile(const std::filesystem::path& path)
    {
        if (!HasBinaryFile(path))
        {
            m_LoggerService.Error("Could not find binary file: {}", path.generic_string());
            GCE_THROW_EXCEPTION;
        }
        return m_BinaryFiles[path.generic_string()];
    }

    Resource<CpuImage>& ResourceManagerService::GetCpuImage(const std::filesystem::path& path)
    {
        if (!HasCpuImage(path))
        {
            m_LoggerService.Error("Could not find cpu image: {}", path.generic_string());
            GCE_THROW_EXCEPTION;
        }
        return m_CpuImages[path.generic_string()];
    }

    Resource<CpuImage>& ResourceManagerService::GetCpuImage(const std::string& name)
    {
        if (!HasCpuImage(name))
        {
            m_LoggerService.Error("Cpu image '{}' not found.", name);
            GCE_THROW_EXCEPTION;
        }
        return m_CpuImages[name];
    }

    Resource<CpuMesh>& ResourceManagerService::GetCpuMesh(const std::string& name)
    {
        if (!HasCpuMesh(name))
        {
            m_LoggerService.Error("Cpu mesh '{}' not found.", name);
            GCE_THROW_EXCEPTION;
        }
        return m_CpuMeshes[name];
    }

    Resource<GpuImage>& ResourceManagerService::GetGpuImage(const std::string& name)
    {
        if (!HasGpuImage(name))
        {
            m_LoggerService.Error("Gpu image '{}' not found.", name);
            GCE_THROW_EXCEPTION;
        }
        return m_GpuImages[name];
    }

    Resource<GpuBuffer>& ResourceManagerService::GetGpuBuffer(const std::string& name)
    {
        if (!HasGpuBuffer(name))
        {
            m_LoggerService.Error("Gpu buffer '{}' not found.", name);
            GCE_THROW_EXCEPTION;
        }
        return m_GpuBuffers[name];
    }

    Resource<GpuMesh>& ResourceManagerService::GetGpuMesh(const std::string& name)
    {
        if (!HasGpuMesh(name))
        {
            m_LoggerService.Error("Gpu mesh '{}' not found.", name);
            GCE_THROW_EXCEPTION;
        }
        return m_GpuMeshes[name];
    }

    Resource<Material>& ResourceManagerService::GetMaterial(const std::string& name)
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

    bool ResourceManagerService::DestroyTextFile(const std::filesystem::path& path)
    {
        if (HasTextFile(path))
        {
            m_TextFiles.erase(path.generic_string());
            return true;
        }

        m_LoggerService.Warning("Text file '{}' not found for deletion.", path.generic_string());
        return false;
    }

    void ResourceManagerService::DestroyTextFiles()
    {
        m_TextFiles.clear();
    }

    bool ResourceManagerService::DestroyBinaryFile(const std::filesystem::path& path)
    {
        if (HasBinaryFile(path))
        {
            m_BinaryFiles.erase(path.generic_string());
            return true;
        }

        m_LoggerService.Warning("Binary file '{}' not found for deletion.", path.generic_string());
        return false;
    }

    void ResourceManagerService::DestroyBinaryFiles()
    {
        m_BinaryFiles.clear();
    }

    bool ResourceManagerService::DestroyCpuImage(const std::filesystem::path& path)
    {
        if (HasCpuImage(path))
        {
            m_CpuImages.erase(path.generic_string());
            return true;
        }

        m_LoggerService.Warning("Cpu image '{}' not found for deletion.", path.generic_string());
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
            Resource<GpuImage>& gpuImage = GetGpuImage(name);
            m_GraphicsService.QueueImageDeletion(*gpuImage);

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
            m_GraphicsService.QueueImageDeletion(*gpuImage.second);
        }

        m_GpuImages.clear();
    }

    bool ResourceManagerService::DestroyGpuBuffer(const std::string& name)
    {
        if (HasGpuBuffer(name))
        {
            Resource<GpuBuffer>& gpuBuffer = GetGpuBuffer(name);
            m_GraphicsService.QueueBufferDeletion(*gpuBuffer);

            m_GpuBuffers.erase(name);
            return true;
        }

        m_LoggerService.Warning("Gpu buffer '{}' not found for deletion.", name);
        return false;
    }

    void ResourceManagerService::DestroyGpuBuffers()
    {
        for (auto& gpuBuffer : m_GpuBuffers)
        {
            m_GraphicsService.QueueBufferDeletion(*gpuBuffer.second);
        }

        m_GpuBuffers.clear();
    }

    bool ResourceManagerService::DestroyGpuMesh(const std::string& name)
    {
        if (HasGpuMesh(name))
        {
            Resource<GpuMesh>& gpuMesh = GetGpuMesh(name);
            m_GraphicsService.QueueBufferDeletion(gpuMesh->m_IndexBuffer);
            m_GraphicsService.QueueBufferDeletion(gpuMesh->m_VertexBuffer);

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
            m_GraphicsService.QueueBufferDeletion(gpuMesh.second->m_IndexBuffer);
            m_GraphicsService.QueueBufferDeletion(gpuMesh.second->m_VertexBuffer);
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