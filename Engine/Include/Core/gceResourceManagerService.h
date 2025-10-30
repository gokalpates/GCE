#pragma once

#include <filesystem>

#include "Core/gceServiceConfiguration.h"
#include "Core/gceLoggerService.h"
#include "Graphics/gceGraphicsService.h"
#include "Core/gceTextFile.h"
#include "Core/gceBinaryFile.h"
#include "Core/gceCpuImage.h"
#include "Core/gceCpuMesh.h"
#include "Core/gceMaterial.h"
#include "Graphics/gceGpuImage.h"
#include "Graphics/gceGpuMesh.h"

namespace gce
{
    class ResourceManagerService
    {
        public:
            ResourceManagerService(const ServiceConfiguration& configuration,
                                   LoggerService& loggerService,
                                   GraphicsService& graphicsService);

            // Service methods.
            void Shutdown();

            void SetBaseResourcePath(const std::filesystem::path& baseResourcePath);
            std::filesystem::path GetBaseResourcePath() const;
            std::filesystem::path GetFullPath(const std::filesystem::path& relativePath) const;

            // Resource creation.
            TextFile& LoadTextFile(const std::filesystem::path& relativePath);
            BinaryFile& LoadBinaryFile(const std::filesystem::path& relativePath);
            CpuImage& LoadCpuImage(const std::filesystem::path& relativePath,
                                   bool flipVertically = false,
                                   int forcedChannelCount = 0);
            CpuImage& CreateCpuImage(const std::string& name,
                                     int width,
                                     int height,
                                     int numberOfChannels,
                                     int channelSizeInBytes);
            CpuMesh& CreateCpuMesh(const std::string& name);
            GpuImage& CreateGpuImage(const std::string& name, const CpuImage& cpuImage, bool generateMipmaps = false);
            GpuMesh& CreateGpuMesh(const std::string& name, const CpuMesh& cpuMesh);
            Material& CreateMaterial(const std::string& name);
            Material& CreateMaterial(const std::string& name, const Material& material);

            // Resource existence.
            bool HasTextFile(const std::filesystem::path& relativePath);
            bool HasBinaryFile(const std::filesystem::path& relativePath);
            bool HasCpuImage(const std::filesystem::path& relativePath);
            bool HasCpuImage(const std::string& name);
            bool HasCpuMesh(const std::string& name);
            bool HasGpuImage(const std::string& name);
            bool HasGpuMesh(const std::string& name);
            bool HasMaterial(const std::string& name);

            // Resource retrieval.
            TextFile& GetTextFile(const std::filesystem::path& relativePath);
            BinaryFile& GetBinaryFile(const std::filesystem::path& relativePath);
            CpuImage& GetCpuImage(const std::filesystem::path& relativePath);
            CpuImage& GetCpuImage(const std::string& name);
            CpuMesh& GetCpuMesh(const std::string& name);
            GpuImage& GetGpuImage(const std::string& name);
            GpuMesh& GetGpuMesh(const std::string& name);
            Material& GetMaterial(const std::string& name);
            void GetGpuImageNames(std::vector<std::string>& names);
            void GetGpuMeshNames(std::vector<std::string>& names);
            void GetMaterialNames(std::vector<std::string>& names);

            // Resource deletion.
            bool DestroyTextFile(const std::filesystem::path& relativePath);
            void DestroyTextFiles();
            bool DestroyBinaryFile(const std::filesystem::path& relativePath);
            void DestroyBinaryFiles();
            bool DestroyCpuImage(const std::filesystem::path& relativePath);
            bool DestroyCpuImage(const std::string& name);
            void DestroyCpuImages();
            bool DestroyCpuMesh(const std::string& name);
            void DestroyCpuMeshes();
            bool DestroyGpuImage(const std::string& name);
            void DestroyGpuImages();
            bool DestroyGpuMesh(const std::string& name);
            void DestroyGpuMeshes();
            bool DestroyMaterial(const std::string& name);
            void DestroyMaterials();

        private:
            LoggerService& m_LoggerService;
            GraphicsService& m_GraphicsService;

            std::filesystem::path m_BaseResourcePath;

            // Resources
            std::unordered_map<std::string, TextFile> m_TextFiles;
            std::unordered_map<std::string, BinaryFile> m_BinaryFiles;
            std::unordered_map<std::string, CpuImage> m_CpuImages;
            std::unordered_map<std::string, CpuMesh> m_CpuMeshes;
            std::unordered_map<std::string, GpuImage> m_GpuImages;
            std::unordered_map<std::string, GpuMesh> m_GpuMeshes;
            std::unordered_map<std::string, Material> m_Materials;
    };
}  // namespace gce