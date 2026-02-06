#pragma once

#include <filesystem>

#include "Core/gceServiceConfiguration.h"
#include "Core/gceLoggerService.h"
#include "Core/gcePathService.h"
#include "Graphics/gceGraphicsService.h"
#include "Core/gceTextFile.h"
#include "Core/gceBinaryFile.h"
#include "Core/gceCpuImage.h"
#include "Core/gceCpuMesh.h"
#include "Core/gceMaterial.h"
#include "Graphics/gceGpuImage.h"
#include "Graphics/gceGpuMesh.h"
#include "Core/gceResource.h"
#include "Core/gcePixelFormat.h"

namespace gce
{
    class ResourceManagerService
    {
        public:
            ResourceManagerService(LoggerService& loggerService, GraphicsService& graphicsService, PathService& pathService);

            // Service methods.
            void Shutdown();

            // Resource creation.
            Resource<TextFile>& LoadTextFile(const std::filesystem::path& path);
            Resource<BinaryFile>& LoadBinaryFile(const std::filesystem::path& path);
            Resource<CpuImage>& LoadCpuImage(const std::filesystem::path& path,
                                             bool flipVertically = false,
                                             int forcedChannelCount = 0);
            Resource<CpuImage>& CreateCpuImage(const std::string& name, glm::ivec2 size, PixelFormat pixelFormat);
            Resource<CpuMesh>& CreateCpuMesh(const std::string& name);
            Resource<GpuImage>& CreateGpuImage(const std::string& name,
                                               const Resource<CpuImage>& cpuImage,
                                               bool generateMipmaps = false);
            Resource<GpuBuffer>& CreateGpuBuffer(const std::string& name, const Resource<GpuBuffer>& gpuBuffer);
            Resource<GpuMesh>& CreateGpuMesh(const std::string& name, const Resource<CpuMesh>& cpuMesh);
            Resource<Material>& CreateMaterial(const std::string& name);
            Resource<Material>& CreateMaterial(const std::string& name, const Resource<Material>& material);

            // Resource existence.
            bool HasTextFile(const std::filesystem::path& path);
            bool HasBinaryFile(const std::filesystem::path& path);
            bool HasCpuImage(const std::filesystem::path& path);
            bool HasCpuImage(const std::string& name);
            bool HasCpuMesh(const std::string& name);
            bool HasGpuImage(const std::string& name);
            bool HasGpuBuffer(const std::string& name);
            bool HasGpuMesh(const std::string& name);
            bool HasMaterial(const std::string& name);

            // Resource retrieval.
            Resource<TextFile>& GetTextFile(const std::filesystem::path& path);
            Resource<BinaryFile>& GetBinaryFile(const std::filesystem::path& path);
            Resource<CpuImage>& GetCpuImage(const std::filesystem::path& path);
            Resource<CpuImage>& GetCpuImage(const std::string& name);
            Resource<CpuMesh>& GetCpuMesh(const std::string& name);
            Resource<GpuImage>& GetGpuImage(const std::string& name);
            Resource<GpuBuffer>& GetGpuBuffer(const std::string& name);
            Resource<GpuMesh>& GetGpuMesh(const std::string& name);
            Resource<Material>& GetMaterial(const std::string& name);
            void GetGpuImageNames(std::vector<std::string>& names);
            void GetGpuMeshNames(std::vector<std::string>& names);
            void GetMaterialNames(std::vector<std::string>& names);

            // Resource deletion.
            bool DestroyTextFile(const std::filesystem::path& path);
            void DestroyTextFiles();
            bool DestroyBinaryFile(const std::filesystem::path& path);
            void DestroyBinaryFiles();
            bool DestroyCpuImage(const std::filesystem::path& path);
            bool DestroyCpuImage(const std::string& name);
            void DestroyCpuImages();
            bool DestroyCpuMesh(const std::string& name);
            void DestroyCpuMeshes();
            bool DestroyGpuImage(const std::string& name);
            void DestroyGpuImages();
            bool DestroyGpuBuffer(const std::string& name);
            void DestroyGpuBuffers();
            bool DestroyGpuMesh(const std::string& name);
            void DestroyGpuMeshes();
            bool DestroyMaterial(const std::string& name);
            void DestroyMaterials();

        private:
            LoggerService& m_LoggerService;
            GraphicsService& m_GraphicsService;
            PathService& m_PathService;

            // Resources
            std::unordered_map<std::string, Resource<TextFile>> m_TextFiles;
            std::unordered_map<std::string, Resource<BinaryFile>> m_BinaryFiles;
            std::unordered_map<std::string, Resource<CpuImage>> m_CpuImages;
            std::unordered_map<std::string, Resource<CpuMesh>> m_CpuMeshes;
            std::unordered_map<std::string, Resource<GpuImage>> m_GpuImages;
            std::unordered_map<std::string, Resource<GpuBuffer>> m_GpuBuffers;
            std::unordered_map<std::string, Resource<GpuMesh>> m_GpuMeshes;
            std::unordered_map<std::string, Resource<Material>> m_Materials;
    };
}  // namespace gce