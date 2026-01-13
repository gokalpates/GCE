#pragma once

#include "Graphics/gceGraphicsService.h"
#include "Graphics/gceShaderService.h"
#include "Core/gceStatisticsService.h"
#include "Core/gceWindowService.h"
#include "Core/gceCameraService.h"
#include "Core/gceInputService.h"
#include "Core/gceResourceManagerService.h"
#include "Core/gcePathService.h"
#include "Graphics/gceGpuMesh.h"

namespace gce
{
    class DebugDrawService
    {
        public:
            DebugDrawService(GraphicsService& graphicsService,
                             ShaderService& shaderService,
                             StatisticsService& statisticsService,
                             WindowService& windowService,
                             CameraService& cameraService,
                             InputService& inputService,
                             ResourceManagerService& resourceManagerService,
                             PathService& pathService);

            void BeginFrame();
            void EndFrame();

            void Initialize(const VkFormat& colorFormat, const VkFormat& depthFormat, uint32_t framesInFlightCount);
            void Shutdown();

            void BeginPoints();
            void BeginLines();
            void BeginLineLoop();
            void BeginLineStrip();
            void BeginTriangles();
            void BeginTriangleStrip();
            void End();

            void Vertex(const glm::dvec3& position);
            void Vertex(const glm::dvec3& position, const glm::vec4& color);
            void Vertex(const glm::dvec3& position, float size);
            void Vertex(const glm::dvec3& position, float size, const glm::vec4& color);

            void SetColor(const glm::vec4& color);
            void SetAlpha(float alpha);
            void SetSize(float size);
            void SetSort(bool enabled);

            void DrawPoint(const glm::dvec3& position, float size, const glm::vec4& color);
            void DrawLine(const glm::dvec3& a, const glm::dvec3& b, float size, const glm::vec4& color);
            void DrawQuad(const glm::dvec3& a, const glm::dvec3& b, const glm::dvec3& c, const glm::dvec3& d);
            void DrawQuad(const glm::dvec3& origin, const glm::vec3& normal, const glm::vec2& size);
            void DrawQuadFilled(const glm::dvec3& a, const glm::dvec3& b, const glm::dvec3& c, const glm::dvec3& d);
            void DrawQuadFilled(const glm::dvec3& origin, const glm::vec3& normal, const glm::vec2& size);
            void DrawCircle(const glm::dvec3& origin, const glm::vec3& normal, float radius, int detail);
            void DrawCircleFilled(const glm::dvec3& origin, const glm::vec3& normal, float radius, int detail);
            void DrawSphere(const glm::dvec3& origin, float radius, int detail);
            void DrawSphereFilled(const glm::dvec3& origin, float radius, int detail);
            void DrawAlignedBox(const glm::dvec3& minimum, const glm::dvec3& maximum);
            void DrawAlignedBoxFilled(const glm::dvec3& minimum, const glm::dvec3& maximum);
            void DrawCylinder(const glm::dvec3& start, const glm::dvec3& end, float radius, int detail);
            void DrawCapsule(const glm::dvec3& start, const glm::dvec3& end, float radius, int detail);
            void DrawPrism(const glm::dvec3& start, const glm::dvec3& end, float radius, int sides);
            void DrawArrow(const glm::dvec3& start, const glm::dvec3& end, float headLength, float headThickness);
            void DrawCone(const glm::dvec3& origin, const glm::vec3& normal, float height, float radius, int detail);
            void DrawConeFilled(const glm::dvec3& origin, const glm::vec3& normal, float height, float radius, int detail);

            void Draw(const VkCommandBuffer& commandBuffer, uint32_t currentFrame);

        private:
            struct DynamicVertexBuffer
            {
                    DynamicVertexBuffer() : m_VertexCapacity(0u)
                    {
                    }

                    uint32_t m_VertexCapacity;
                    GpuBuffer m_Buffer;
            };

            struct DrawData
            {
                    DrawData() : m_StartingOffset(0ull), m_VertexCount(0u)
                    {
                    }

                    DrawData(uint64_t startingOffset, uint32_t vertexCount)
                        : m_StartingOffset(startingOffset), m_VertexCount(vertexCount)
                    {
                    }

                    uint64_t m_StartingOffset;
                    uint32_t m_VertexCount;
            };

            struct CopyData
            {
                    CopyData() : m_StartingOffset(0ull)
                    {
                    }

                    CopyData(uint64_t startingOffset, CpuBufferView sourceBufferView)
                        : m_StartingOffset(startingOffset), m_SourceBufferView(sourceBufferView)
                    {
                    }

                    uint64_t m_StartingOffset;
                    CpuBufferView m_SourceBufferView;
            };

            void CreatePointPipeline(const VkFormat& colorFormat, const VkFormat& depthFormat);
            void CreateLinePipeline(const VkFormat& colorFormat, const VkFormat& depthFormat);
            void CreateTrianglePipeline(const VkFormat& colorFormat, const VkFormat& depthFormat);
            void DestroyPipelines();

            void CreateDynamicVertexBuffers(uint32_t framesInFlightCount);
            void DestroyDynamicVertexBuffers();
            void PrepareDynamicVertexBuffers(uint32_t currentFrame);

            void AllocateDynamicVertexBuffer(DynamicVertexBuffer& dynamicVertexBuffer,
                                             uint32_t vertexCapacity,
                                             uint64_t vertexSizeInBytes,
                                             const std::string& debugName);
            void FreeDynamicVertexBuffer(DynamicVertexBuffer& dynamicVertexBuffer);
            void WriteToDynamicVertexBuffer(DynamicVertexBuffer& targetDynamicVertexBuffer,
                                            uint64_t startingOffset,
                                            const CpuBufferView& buffer);

            void InitializeStyle();

            GraphicsService& m_GraphicsService;
            ShaderService& m_ShaderService;
            StatisticsService& m_StatisticsService;
            WindowService& m_WindowService;
            CameraService& m_CameraService;
            InputService& m_InputService;
            ResourceManagerService& m_ResourceManagerService;
            PathService& m_PathService;

            glm::dvec3 m_CameraPosition;

            VkPipelineLayout m_CommonPipelineLayout;
            VkPipeline m_PointPipeline;
            VkPipeline m_LinePipeline;
            VkPipeline m_TrianglePipeline;

            std::vector<DynamicVertexBuffer> m_DynamicVertexBuffers;

            std::vector<DrawData> m_PointDrawDatas;
            std::vector<DrawData> m_LineDrawDatas;
            std::vector<DrawData> m_TriangleDrawDatas;
    };
}  // namespace gce