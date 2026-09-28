#include "Graphics/gceDebugDrawService.h"

#include <imgui.h>
#include <im3d.h>
#include <im3d_math.h>

#include "Graphics/gceGraphicsPipelineBuilder.h"

namespace gce
{
    namespace
    {
        Im3d::Vec3 ToIm3dVec3(const glm::vec3& v)
        {
            return {v.x, v.y, v.z};
        }

        Im3d::Vec4 ToIm3dVec4(const glm::vec4& v)
        {
            return {v.x, v.y, v.z, v.w};
        }
    }  // namespace

    struct PushConstant
    {
            glm::mat4 m_ViewProjection;
            glm::vec2 m_Viewport;
    };

    DebugDrawService::DebugDrawService(GraphicsService& graphicsService,
                                       ShaderService& shaderService,
                                       StatisticsService& statisticsService,
                                       WindowService& windowService,
                                       CameraService& cameraService,
                                       InputService& inputService,
                                       ResourceManagerService& resourceManagerService,
                                       PathService& pathService)
        : m_GraphicsService(graphicsService),
          m_ShaderService(shaderService),
          m_StatisticsService(statisticsService),
          m_WindowService(windowService),
          m_CameraService(cameraService),
          m_InputService(inputService),
          m_ResourceManagerService(resourceManagerService),
          m_PathService(pathService),
          m_CameraPosition(0.0),
          m_CommonPipelineLayout(VK_NULL_HANDLE),
          m_PointPipeline(VK_NULL_HANDLE),
          m_LinePipeline(VK_NULL_HANDLE),
          m_TrianglePipeline(VK_NULL_HANDLE)
    {
    }

    void DebugDrawService::BeginFrame()
    {
        auto framebufferSize = m_WindowService.GetFramebufferSize();
        auto cursorPosition = m_InputService.GetMousePosition();
        auto* activeCamera = m_CameraService.GetActiveCamera();

        m_CameraPosition = activeCamera->GetCameraPosition();
        const auto& cameraDirection = activeCamera->GetCameraDirection();
        const auto& cameraViewMatrix = activeCamera->GetRotationOnlyViewMatrix();
        const auto& cameraProjectionMatrix = activeCamera->GetProjectionMatrix();
        glm::mat4 cameraWorldMatrix = glm::inverse(cameraViewMatrix);

        Im3d::AppData& appData = Im3d::GetAppData();
        appData.m_deltaTime = static_cast<float>(m_StatisticsService.GetDeltaTimeAsSeconds());
        appData.m_viewportSize = Im3d::Vec2(static_cast<float>(framebufferSize.x), static_cast<float>(framebufferSize.y));
        appData.m_viewOrigin = Im3d::Vec3(0.f, 0.f, 0.f);
        appData.m_viewDirection = Im3d::Vec3(static_cast<float>(cameraDirection.x), static_cast<float>(cameraDirection.y),
                                             static_cast<float>(cameraDirection.z));
        appData.m_worldUp = Im3d::Vec3(0.f, 1.f, 0.f);
        appData.m_projOrtho = false;
        appData.m_projScaleY = tanf(glm::radians(static_cast<float>(activeCamera->GetCameraFov())) * 0.5f) * 2.0f;

        Im3d::Vec3 rayOrigin(0.f, 0.f, 0.f);
        Im3d::Vec3 rayDirection(0.f, 0.f, 0.f);

        cursorPosition = (cursorPosition / glm::vec2(framebufferSize.x, framebufferSize.y)) * 2.f - 1.f;
        cursorPosition.y = -cursorPosition.y;

        rayOrigin = appData.m_viewOrigin;
        rayDirection.x = cursorPosition.x / static_cast<float>(cameraProjectionMatrix[0][0]);
        rayDirection.y = cursorPosition.y / static_cast<float>(cameraProjectionMatrix[1][1]);
        rayDirection.z = -1.0f;

        auto glmRayDirection =
            cameraWorldMatrix * glm::vec4(glm::normalize(glm::vec3(rayDirection.x, rayDirection.y, rayDirection.z)), 0.0f);
        rayDirection = Im3d::Vec4(glmRayDirection.x, glmRayDirection.y, glmRayDirection.z, glmRayDirection.w);

        appData.m_cursorRayOrigin = rayOrigin;
        appData.m_cursorRayDirection = rayDirection;

        if (!ImGui::IsAnyItemActive())
        {
            appData.m_keyDown[Im3d::Action_Select] = m_InputService.IsMouseButtonPressed(SDL_BUTTON_LEFT);
            appData.m_keyDown[Im3d::Action_GizmoLocal] = m_InputService.IsKeyPressed(SDL_SCANCODE_F);
            appData.m_keyDown[Im3d::Action_GizmoTranslation] = m_InputService.IsKeyPressed(SDL_SCANCODE_T);
            appData.m_keyDown[Im3d::Action_GizmoRotation] = m_InputService.IsKeyPressed(SDL_SCANCODE_R);
            appData.m_keyDown[Im3d::Action_GizmoScale] = m_InputService.IsKeyPressed(SDL_SCANCODE_E);

            bool controlDown = m_InputService.IsKeyPressed(SDL_SCANCODE_LCTRL);
            appData.m_snapTranslation = controlDown ? 0.5f : 0.0f;
            appData.m_snapRotation = controlDown ? Im3d::Radians(30.0f) : 0.0f;
            appData.m_snapScale = controlDown ? 0.5f : 0.0f;
        }

        Im3d::NewFrame();
    }

    void DebugDrawService::EndFrame()
    {
        Im3d::EndFrame();
    }

    void DebugDrawService::Initialize(const VkFormat& colorFormat, const VkFormat& depthFormat, uint32_t framesInFlightCount)
    {
        CreatePointPipeline(colorFormat, depthFormat);
        CreateLinePipeline(colorFormat, depthFormat);
        CreateTrianglePipeline(colorFormat, depthFormat);

        CreateDynamicVertexBuffers(framesInFlightCount);

        InitializeStyle();
    }

    void DebugDrawService::Shutdown()
    {
        DestroyDynamicVertexBuffers();

        DestroyPipelines();
    }

    void DebugDrawService::BeginPoints()
    {
        Im3d::BeginPoints();
    }

    void DebugDrawService::BeginLines()
    {
        Im3d::BeginLines();
    }

    void DebugDrawService::BeginLineLoop()
    {
        Im3d::BeginLineLoop();
    }

    void DebugDrawService::BeginLineStrip()
    {
        Im3d::BeginLineStrip();
    }

    void DebugDrawService::BeginTriangles()
    {
        Im3d::BeginTriangles();
    }

    void DebugDrawService::BeginTriangleStrip()
    {
        Im3d::BeginTriangleStrip();
    }

    void DebugDrawService::End()
    {
        Im3d::End();
    }

    void DebugDrawService::Vertex(const glm::dvec3& position)
    {
        Im3d::Vertex(ToIm3dVec3(position - m_CameraPosition));
    }

    void DebugDrawService::Vertex(const glm::dvec3& position, const glm::vec4& color)
    {
        Im3d::Vertex(ToIm3dVec3(position - m_CameraPosition), ToIm3dVec4(color));
    }

    void DebugDrawService::Vertex(const glm::dvec3& position, float size)
    {
        Im3d::Vertex(ToIm3dVec3(position - m_CameraPosition), size);
    }

    void DebugDrawService::Vertex(const glm::dvec3& position, float size, const glm::vec4& color)
    {
        Im3d::Vertex(ToIm3dVec3(position - m_CameraPosition), size, ToIm3dVec4(color));
    }

    void DebugDrawService::SetColor(const glm::vec4& color)
    {
        Im3d::SetColor(ToIm3dVec4(color));
    }

    void DebugDrawService::SetAlpha(float alpha)
    {
        Im3d::SetAlpha(alpha);
    }

    void DebugDrawService::SetSize(float size)
    {
        Im3d::SetSize(size);
    }

    void DebugDrawService::SetSort(bool enabled)
    {
        Im3d::EnableSorting(enabled);
    }

    void DebugDrawService::DrawPoint(const glm::dvec3& position, float size, const glm::vec4& color)
    {
        Im3d::DrawPoint(ToIm3dVec3(position - m_CameraPosition), size, ToIm3dVec4(color));
    }

    void DebugDrawService::DrawLine(const glm::dvec3& a, const glm::dvec3& b, float size, const glm::vec4& color)
    {
        Im3d::DrawLine(ToIm3dVec3(a - m_CameraPosition), ToIm3dVec3(b - m_CameraPosition), size, ToIm3dVec4(color));
    }

    void DebugDrawService::DrawQuad(const glm::dvec3& a, const glm::dvec3& b, const glm::dvec3& c, const glm::dvec3& d)
    {
        Im3d::DrawQuad(ToIm3dVec3(a - m_CameraPosition), ToIm3dVec3(b - m_CameraPosition), ToIm3dVec3(c - m_CameraPosition),
                       ToIm3dVec3(d - m_CameraPosition));
    }

    void DebugDrawService::DrawQuad(const glm::dvec3& origin, const glm::vec3& normal, const glm::vec2& size)
    {
        Im3d::DrawQuad(ToIm3dVec3(origin - m_CameraPosition), ToIm3dVec3(normal), Im3d::Vec2(size.x, size.y));
    }

    void DebugDrawService::DrawQuadFilled(const glm::dvec3& a, const glm::dvec3& b, const glm::dvec3& c, const glm::dvec3& d)
    {
        Im3d::DrawQuadFilled(ToIm3dVec3(a - m_CameraPosition), ToIm3dVec3(b - m_CameraPosition),
                             ToIm3dVec3(c - m_CameraPosition), ToIm3dVec3(d - m_CameraPosition));
    }

    void DebugDrawService::DrawQuadFilled(const glm::dvec3& origin, const glm::vec3& normal, const glm::vec2& size)
    {
        Im3d::DrawQuadFilled(ToIm3dVec3(origin - m_CameraPosition), ToIm3dVec3(normal), Im3d::Vec2(size.x, size.y));
    }

    void DebugDrawService::DrawCircle(const glm::dvec3& origin, const glm::vec3& normal, float radius, int detail)
    {
        Im3d::DrawCircle(ToIm3dVec3(origin - m_CameraPosition), ToIm3dVec3(normal), radius, detail);
    }

    void DebugDrawService::DrawCircleFilled(const glm::dvec3& origin, const glm::vec3& normal, float radius, int detail)
    {
        Im3d::DrawCircleFilled(ToIm3dVec3(origin - m_CameraPosition), ToIm3dVec3(normal), radius, detail);
    }

    void DebugDrawService::DrawSphere(const glm::dvec3& origin, float radius, int detail)
    {
        Im3d::DrawSphere(ToIm3dVec3(origin - m_CameraPosition), radius, detail);
    }

    void DebugDrawService::DrawSphereFilled(const glm::dvec3& origin, float radius, int detail)
    {
        Im3d::DrawSphereFilled(ToIm3dVec3(origin - m_CameraPosition), radius, detail);
    }

    void DebugDrawService::DrawAlignedBox(const glm::dvec3& minimum, const glm::dvec3& maximum)
    {
        Im3d::DrawAlignedBox(ToIm3dVec3(minimum - m_CameraPosition), ToIm3dVec3(maximum - m_CameraPosition));
    }

    void DebugDrawService::DrawAlignedBoxFilled(const glm::dvec3& minimum, const glm::dvec3& maximum)
    {
        Im3d::DrawAlignedBoxFilled(ToIm3dVec3(minimum - m_CameraPosition), ToIm3dVec3(maximum - m_CameraPosition));
    }

    void DebugDrawService::DrawCylinder(const glm::dvec3& start, const glm::dvec3& end, float radius, int detail)
    {
        Im3d::DrawCylinder(ToIm3dVec3(start - m_CameraPosition), ToIm3dVec3(end - m_CameraPosition), radius, detail);
    }

    void DebugDrawService::DrawCapsule(const glm::dvec3& start, const glm::dvec3& end, float radius, int detail)
    {
        Im3d::DrawCapsule(ToIm3dVec3(start - m_CameraPosition), ToIm3dVec3(end - m_CameraPosition), radius, detail);
    }

    void DebugDrawService::DrawPrism(const glm::dvec3& start, const glm::dvec3& end, float radius, int sides)
    {
        Im3d::DrawPrism(ToIm3dVec3(start - m_CameraPosition), ToIm3dVec3(end - m_CameraPosition), radius, sides);
    }

    void DebugDrawService::DrawArrow(const glm::dvec3& start, const glm::dvec3& end, float headLength, float headThickness)
    {
        Im3d::DrawArrow(ToIm3dVec3(start - m_CameraPosition), ToIm3dVec3(end - m_CameraPosition), headLength, headThickness);
    }

    void DebugDrawService::DrawCone(const glm::dvec3& origin, const glm::vec3& normal, float height, float radius, int detail)
    {
        Im3d::DrawCone(ToIm3dVec3(origin - m_CameraPosition), ToIm3dVec3(normal), height, radius, detail);
    }

    void DebugDrawService::DrawConeFilled(const glm::dvec3& origin,
                                          const glm::vec3& normal,
                                          float height,
                                          float radius,
                                          int detail)
    {
        Im3d::DrawConeFilled(ToIm3dVec3(origin - m_CameraPosition), ToIm3dVec3(normal), height, radius, detail);
    }

    void DebugDrawService::Draw(const VkCommandBuffer& commandBuffer, uint32_t currentFrame)
    {
        PrepareDynamicVertexBuffers(currentFrame);

        auto framebufferSize = m_WindowService.GetFramebufferSize();
        auto* activeCamera = m_CameraService.GetActiveCamera();

        PushConstant pushConstant{};
        pushConstant.m_ViewProjection = activeCamera->GetProjectionMatrix() * activeCamera->GetRotationOnlyViewMatrix();
        pushConstant.m_Viewport.x = static_cast<float>(framebufferSize.x);
        pushConstant.m_Viewport.y = static_cast<float>(framebufferSize.y);

        vkCmdPushConstants(commandBuffer, m_CommonPipelineLayout, VK_SHADER_STAGE_ALL, 0u, sizeof(PushConstant), &pushConstant);

        if (!m_TriangleDrawDatas.empty())
        {
            m_GraphicsService.BeginCommandLabel(commandBuffer, "Debug Draw Triangle Pipeline");

            vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_TrianglePipeline);

            for (auto& drawData : m_TriangleDrawDatas)
            {
                vkCmdBindVertexBuffers(commandBuffer, 0u, 1u, &m_DynamicVertexBuffers[currentFrame].m_Buffer.m_Buffer,
                                       &drawData.m_StartingOffset);
                vkCmdDraw(commandBuffer, drawData.m_VertexCount, 1u, 0u, 0u);
            }

            m_GraphicsService.EndCommandLabel(commandBuffer);
        }

        if (!m_LineDrawDatas.empty())
        {
            m_GraphicsService.BeginCommandLabel(commandBuffer, "Debug Draw Line Pipeline");

            vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_LinePipeline);

            for (auto& drawData : m_LineDrawDatas)
            {
                vkCmdBindVertexBuffers(commandBuffer, 0u, 1u, &m_DynamicVertexBuffers[currentFrame].m_Buffer.m_Buffer,
                                       &drawData.m_StartingOffset);
                vkCmdDraw(commandBuffer, drawData.m_VertexCount, 1u, 0u, 0u);
            }

            m_GraphicsService.EndCommandLabel(commandBuffer);
        }

        if (!m_PointDrawDatas.empty())
        {
            m_GraphicsService.BeginCommandLabel(commandBuffer, "Debug Draw Point Pipeline");

            vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_PointPipeline);

            for (auto& drawData : m_PointDrawDatas)
            {
                vkCmdBindVertexBuffers(commandBuffer, 0u, 1u, &m_DynamicVertexBuffers[currentFrame].m_Buffer.m_Buffer,
                                       &drawData.m_StartingOffset);
                vkCmdDraw(commandBuffer, drawData.m_VertexCount, 1u, 0u, 0u);
            }

            m_GraphicsService.EndCommandLabel(commandBuffer);
        }
    }

    void DebugDrawService::CreatePointPipeline(const VkFormat& colorFormat, const VkFormat& depthFormat)
    {
        VkPushConstantRange pushConstantRange = {};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_ALL;
        pushConstantRange.offset = 0u;
        pushConstantRange.size = sizeof(PushConstant);

        VkPipelineLayoutCreateInfo pipelineLayoutCreateInfo = {};
        pipelineLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutCreateInfo.pNext = nullptr;
        pipelineLayoutCreateInfo.setLayoutCount = 0u;
        pipelineLayoutCreateInfo.pSetLayouts = nullptr;
        pipelineLayoutCreateInfo.pushConstantRangeCount = 1u;
        pipelineLayoutCreateInfo.pPushConstantRanges = &pushConstantRange;

        m_CommonPipelineLayout =
            m_GraphicsService.CreatePipelineLayout(pipelineLayoutCreateInfo, "Service_DebugDrawCommonPipelineLayout");

        VkPipelineRenderingCreateInfo renderingInfo = {};
        renderingInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
        renderingInfo.pNext = nullptr;
        renderingInfo.colorAttachmentCount = 1u;
        renderingInfo.pColorAttachmentFormats = &colorFormat;
        renderingInfo.depthAttachmentFormat = depthFormat;
        renderingInfo.stencilAttachmentFormat = VK_FORMAT_UNDEFINED;
        renderingInfo.viewMask = 0u;

        TextFile vertexShaderFile;
        TextFile fragmentShaderFile;

        vertexShaderFile.LoadFromDisk(m_PathService.Resolve("EngineAsset/Shader/DebugDrawPoint.vert"));
        fragmentShaderFile.LoadFromDisk(m_PathService.Resolve("EngineAsset/Shader/DebugDrawPoint.frag"));

        std::vector<uint32_t> compiledVertexShader;
        std::vector<uint32_t> compiledFragmentShader;

        m_ShaderService.CompileShader(vertexShaderFile.GetText(), compiledVertexShader,
                                      {ShaderLanguage::Glsl, ShaderStage::Vertex, GCE_BUILD_TYPE_RELEASE});

        m_ShaderService.CompileShader(fragmentShaderFile.GetText(), compiledFragmentShader,
                                      {ShaderLanguage::Glsl, ShaderStage::Fragment, GCE_BUILD_TYPE_RELEASE});

        auto vertexShaderModule =
            m_GraphicsService.CreateShaderModule(compiledVertexShader, "Service_DebugDrawPointVertexShaderModule");
        auto fragmentShaderModule =
            m_GraphicsService.CreateShaderModule(compiledFragmentShader, "Service_DebugDrawPointFragmentShaderModule");

        std::vector<VkPipelineShaderStageCreateInfo> shaderStages;
        m_GraphicsService.CreateShaderStages(vertexShaderModule, fragmentShaderModule, shaderStages);

        std::vector<VkVertexInputBindingDescription> bindings(1u);
        bindings[0].binding = 0u;
        bindings[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        bindings[0].stride = 20u;

        std::vector<VkVertexInputAttributeDescription> attributes(2u);
        attributes[0].binding = 0u;
        attributes[0].location = 0u;
        attributes[0].format = VK_FORMAT_R32G32B32A32_SFLOAT;
        attributes[0].offset = 0u;

        attributes[1].binding = 0u;
        attributes[1].location = 1u;
        attributes[1].format = VK_FORMAT_R8G8B8A8_UNORM;
        attributes[1].offset = 16u;

        VkPipelineColorBlendAttachmentState blendState = {};
        blendState.blendEnable = VK_TRUE;
        blendState.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
        blendState.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        blendState.colorBlendOp = VK_BLEND_OP_ADD;
        blendState.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        blendState.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        blendState.alphaBlendOp = VK_BLEND_OP_ADD;
        blendState.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;

        std::vector<VkDynamicState> dynamicStates = {VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT, VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT};

        GraphicsPipelineBuilder builder;
        builder.SetRenderingInfo(renderingInfo);
        builder.SetShaderStages(shaderStages);
        builder.SetVertexInputState(bindings, attributes);
        builder.SetPrimitiveTopology(VK_PRIMITIVE_TOPOLOGY_POINT_LIST);
        builder.SetCullMode(VK_CULL_MODE_NONE);
        builder.SetDepthStencilState(false, false, false);
        builder.SetColorBlendAttachment(blendState);
        builder.SetPipelineLayout(m_CommonPipelineLayout);
        builder.SetDynamicState(dynamicStates);

        m_PointPipeline = m_GraphicsService.CreateGraphicsPipeline(builder.Build(), "Service_DebugDrawPointGraphicsPipeline");

        m_GraphicsService.DestroyShaderModule(fragmentShaderModule);
        m_GraphicsService.DestroyShaderModule(vertexShaderModule);
    }

    void DebugDrawService::CreateLinePipeline(const VkFormat& colorFormat, const VkFormat& depthFormat)
    {
        VkPipelineRenderingCreateInfo renderingInfo = {};
        renderingInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
        renderingInfo.pNext = nullptr;
        renderingInfo.colorAttachmentCount = 1u;
        renderingInfo.pColorAttachmentFormats = &colorFormat;
        renderingInfo.depthAttachmentFormat = depthFormat;
        renderingInfo.stencilAttachmentFormat = VK_FORMAT_UNDEFINED;

        TextFile vertexShaderFile;
        TextFile geometryShaderFile;
        TextFile fragmentShaderFile;

        vertexShaderFile.LoadFromDisk(m_PathService.Resolve("EngineAsset/Shader/DebugDrawLine.vert"));
        geometryShaderFile.LoadFromDisk(m_PathService.Resolve("EngineAsset/Shader/DebugDrawLine.geom"));
        fragmentShaderFile.LoadFromDisk(m_PathService.Resolve("EngineAsset/Shader/DebugDrawLine.frag"));

        std::vector<uint32_t> compiledVertexShader;
        std::vector<uint32_t> compiledGeometryShader;
        std::vector<uint32_t> compiledFragmentShader;

        m_ShaderService.CompileShader(vertexShaderFile.GetText(), compiledVertexShader,
                                      {ShaderLanguage::Glsl, ShaderStage::Vertex, GCE_BUILD_TYPE_RELEASE});

        m_ShaderService.CompileShader(geometryShaderFile.GetText(), compiledGeometryShader,
                                      {ShaderLanguage::Glsl, ShaderStage::Geometry, GCE_BUILD_TYPE_RELEASE});

        m_ShaderService.CompileShader(fragmentShaderFile.GetText(), compiledFragmentShader,
                                      {ShaderLanguage::Glsl, ShaderStage::Fragment, GCE_BUILD_TYPE_RELEASE});

        auto vertexShaderModule =
            m_GraphicsService.CreateShaderModule(compiledVertexShader, "Service_DebugDrawLineVertexShaderModule");
        auto geometryShaderModule =
            m_GraphicsService.CreateShaderModule(compiledGeometryShader, "Service_DebugDrawLineGeometryShaderModule");
        auto fragmentShaderModule =
            m_GraphicsService.CreateShaderModule(compiledFragmentShader, "Service_DebugDrawLineFragmentShaderModule");

        std::vector<VkPipelineShaderStageCreateInfo> stages;
        m_GraphicsService.CreateShaderStages(vertexShaderModule, geometryShaderModule, fragmentShaderModule, stages);

        std::vector<VkVertexInputBindingDescription> bindings(1u);
        bindings[0].binding = 0u;
        bindings[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        bindings[0].stride = 20u;

        std::vector<VkVertexInputAttributeDescription> attributes(2u);
        attributes[0].binding = 0u;
        attributes[0].format = VK_FORMAT_R32G32B32A32_SFLOAT;
        attributes[0].location = 0u;
        attributes[0].offset = 0u;

        attributes[1].binding = 0u;
        attributes[1].format = VK_FORMAT_R8G8B8A8_UNORM;
        attributes[1].location = 1u;
        attributes[1].offset = 16u;

        VkPipelineColorBlendAttachmentState blendState = {};
        blendState.blendEnable = VK_TRUE;
        blendState.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
        blendState.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        blendState.colorBlendOp = VK_BLEND_OP_ADD;
        blendState.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        blendState.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        blendState.alphaBlendOp = VK_BLEND_OP_ADD;
        blendState.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;

        std::vector<VkDynamicState> dynamicStates = {VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT, VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT};

        GraphicsPipelineBuilder builder;
        builder.SetRenderingInfo(renderingInfo);
        builder.SetVertexInputState(bindings, attributes);
        builder.SetPrimitiveTopology(VK_PRIMITIVE_TOPOLOGY_LINE_LIST);
        builder.SetShaderStages(stages);
        builder.SetCullMode(VK_CULL_MODE_NONE);
        builder.SetDepthStencilState(false, false, false);
        builder.SetColorBlendAttachment(blendState);
        builder.SetDynamicState(dynamicStates);
        builder.SetPipelineLayout(m_CommonPipelineLayout);

        m_LinePipeline = m_GraphicsService.CreateGraphicsPipeline(builder.Build(), "Service_DebugDrawLineGraphicsPipeline");

        m_GraphicsService.DestroyShaderModule(fragmentShaderModule);
        m_GraphicsService.DestroyShaderModule(geometryShaderModule);
        m_GraphicsService.DestroyShaderModule(vertexShaderModule);
    }

    void DebugDrawService::CreateTrianglePipeline(const VkFormat& colorFormat, const VkFormat& depthFormat)
    {
        VkPipelineRenderingCreateInfo renderingInfo = {};
        renderingInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
        renderingInfo.pNext = nullptr;
        renderingInfo.colorAttachmentCount = 1u;
        renderingInfo.pColorAttachmentFormats = &colorFormat;
        renderingInfo.depthAttachmentFormat = depthFormat;
        renderingInfo.stencilAttachmentFormat = VK_FORMAT_UNDEFINED;
        renderingInfo.viewMask = 0u;

        TextFile vertexShaderFile;
        TextFile fragmentShaderFile;

        vertexShaderFile.LoadFromDisk(m_PathService.Resolve("EngineAsset/Shader/DebugDrawTriangle.vert"));
        fragmentShaderFile.LoadFromDisk(m_PathService.Resolve("EngineAsset/Shader/DebugDrawTriangle.frag"));

        std::vector<uint32_t> compiledVertexShader;
        std::vector<uint32_t> compiledFragmentShader;

        m_ShaderService.CompileShader(vertexShaderFile.GetText(), compiledVertexShader,
                                      {ShaderLanguage::Glsl, ShaderStage::Vertex, GCE_BUILD_TYPE_RELEASE});

        m_ShaderService.CompileShader(fragmentShaderFile.GetText(), compiledFragmentShader,
                                      {ShaderLanguage::Glsl, ShaderStage::Fragment, GCE_BUILD_TYPE_RELEASE});

        auto vertexShaderModule =
            m_GraphicsService.CreateShaderModule(compiledVertexShader, "Service_DebugDrawTriangleVertexShaderModule");
        auto fragmentShaderModule =
            m_GraphicsService.CreateShaderModule(compiledFragmentShader, "Service_DebugDrawTriangleFragmentShaderModule");

        std::vector<VkPipelineShaderStageCreateInfo> shaderStages;
        m_GraphicsService.CreateShaderStages(vertexShaderModule, fragmentShaderModule, shaderStages);

        std::vector<VkVertexInputBindingDescription> bindings(1u);
        bindings[0].binding = 0u;
        bindings[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        bindings[0].stride = 20u;

        std::vector<VkVertexInputAttributeDescription> attributes(2u);
        attributes[0].binding = 0u;
        attributes[0].location = 0u;
        attributes[0].format = VK_FORMAT_R32G32B32A32_SFLOAT;
        attributes[0].offset = 0u;

        attributes[1].binding = 0u;
        attributes[1].location = 1u;
        attributes[1].format = VK_FORMAT_R8G8B8A8_UNORM;
        attributes[1].offset = 16u;

        VkPipelineColorBlendAttachmentState blendState = {};
        blendState.blendEnable = VK_TRUE;
        blendState.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
        blendState.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        blendState.colorBlendOp = VK_BLEND_OP_ADD;
        blendState.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        blendState.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        blendState.alphaBlendOp = VK_BLEND_OP_ADD;
        blendState.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;

        std::vector<VkDynamicState> dynamicStates = {VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT, VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT};

        GraphicsPipelineBuilder builder;
        builder.SetRenderingInfo(renderingInfo);
        builder.SetShaderStages(shaderStages);
        builder.SetVertexInputState(bindings, attributes);
        builder.SetPrimitiveTopology(VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
        builder.SetCullMode(VK_CULL_MODE_NONE);
        builder.SetDepthStencilState(false, false, false);
        builder.SetColorBlendAttachment(blendState);
        builder.SetPipelineLayout(m_CommonPipelineLayout);
        builder.SetDynamicState(dynamicStates);

        m_TrianglePipeline =
            m_GraphicsService.CreateGraphicsPipeline(builder.Build(), "Service_DebugDrawTriangleGraphicsPipeline");

        m_GraphicsService.DestroyShaderModule(fragmentShaderModule);
        m_GraphicsService.DestroyShaderModule(vertexShaderModule);
    }

    void DebugDrawService::DestroyPipelines()
    {
        m_GraphicsService.DestroyGraphicsPipeline(m_TrianglePipeline);
        m_GraphicsService.DestroyGraphicsPipeline(m_LinePipeline);
        m_GraphicsService.DestroyGraphicsPipeline(m_PointPipeline);
        m_GraphicsService.DestroyPipelineLayout(m_CommonPipelineLayout);
    }

    void DebugDrawService::CreateDynamicVertexBuffers(uint32_t framesInFlightCount)
    {
        m_DynamicVertexBuffers.resize(framesInFlightCount);

        constexpr uint32_t kDynamicVertexCapacity = 52428u;
        constexpr uint32_t kVertexSizeInBytes = 20ull;

        for (size_t i = 0; i < m_DynamicVertexBuffers.size(); i++)
        {
            AllocateDynamicVertexBuffer(m_DynamicVertexBuffers[i], kDynamicVertexCapacity, kVertexSizeInBytes,
                                        "Service_DebugDrawVertexBuffer" + std::to_string(i));
        }
    }

    void DebugDrawService::DestroyDynamicVertexBuffers()
    {
        m_TriangleDrawDatas.clear();
        m_LineDrawDatas.clear();
        m_PointDrawDatas.clear();

        for (auto& dynamicVertexBuffer : m_DynamicVertexBuffers)
        {
            FreeDynamicVertexBuffer(dynamicVertexBuffer);
        }
    }

    void DebugDrawService::PrepareDynamicVertexBuffers(uint32_t currentFrame)
    {
        std::vector<CopyData> copyDatas;
        m_PointDrawDatas.clear();
        m_LineDrawDatas.clear();
        m_TriangleDrawDatas.clear();

        uint32_t totalVertexCount = 0u;
        uint64_t currentOffset = 0ull;
        constexpr uint64_t kVertexSize = sizeof(Im3d::VertexData);

        const Im3d::DrawList* drawLists = Im3d::GetDrawLists();
        const uint32_t drawListCount = Im3d::GetDrawListCount();

        copyDatas.reserve(drawListCount);
        m_PointDrawDatas.reserve(drawListCount);
        m_LineDrawDatas.reserve(drawListCount);
        m_TriangleDrawDatas.reserve(drawListCount);

        for (uint32_t i = 0; i < drawListCount; i++)
        {
            const Im3d::DrawList& drawList = drawLists[i];

            const void* vertexData = drawList.m_vertexData;
            const uint32_t vertexCount = drawList.m_vertexCount;
            const uint64_t sizeInBytes = static_cast<uint64_t>(vertexCount) * kVertexSize;

            CopyData copyData(currentOffset, CpuBufferView(vertexData, sizeInBytes));
            DrawData drawData(currentOffset, vertexCount);

            switch (drawList.m_primType)
            {
                case Im3d::DrawPrimitive_Points:
                    copyDatas.push_back(copyData);
                    m_PointDrawDatas.push_back(drawData);
                    break;

                case Im3d::DrawPrimitive_Lines:
                    copyDatas.push_back(copyData);
                    m_LineDrawDatas.push_back(drawData);
                    break;

                case Im3d::DrawPrimitive_Triangles:
                    copyDatas.push_back(copyData);
                    m_TriangleDrawDatas.push_back(drawData);
                    break;

                case Im3d::DrawPrimitive_Count:
                    break;
            }

            totalVertexCount += vertexCount;
            currentOffset += sizeInBytes;
        }

        if (m_DynamicVertexBuffers[currentFrame].m_VertexCapacity < totalVertexCount)
        {
            FreeDynamicVertexBuffer(m_DynamicVertexBuffers[currentFrame]);
            AllocateDynamicVertexBuffer(m_DynamicVertexBuffers[currentFrame], 2u * totalVertexCount, kVertexSize,
                                        "Service_DebugDrawVertexBuffer" + std::to_string(currentFrame));
        }

        for (auto& copyData : copyDatas)
        {
            WriteToDynamicVertexBuffer(m_DynamicVertexBuffers[currentFrame], copyData.m_StartingOffset,
                                       copyData.m_SourceBufferView);
        }
    }

    void DebugDrawService::AllocateDynamicVertexBuffer(DynamicVertexBuffer& dynamicVertexBuffer,
                                                       uint32_t vertexCapacity,
                                                       uint64_t vertexSizeInBytes,
                                                       const std::string& debugName)
    {
        dynamicVertexBuffer.m_VertexCapacity = vertexCapacity;

        uint64_t bufferSizeInBytes = static_cast<uint64_t>(vertexCapacity) * vertexSizeInBytes;

        dynamicVertexBuffer.m_Buffer = m_GraphicsService.CreateGpuBuffer(
            bufferSizeInBytes, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT, debugName);
    }

    void DebugDrawService::FreeDynamicVertexBuffer(DynamicVertexBuffer& dynamicVertexBuffer)
    {
        dynamicVertexBuffer.m_VertexCapacity = 0u;
        m_GraphicsService.QueueBufferDeletion(dynamicVertexBuffer.m_Buffer);
    }

    void DebugDrawService::WriteToDynamicVertexBuffer(DynamicVertexBuffer& dynamicVertexBuffer,
                                                      uint64_t startingOffset,
                                                      const CpuBufferView& buffer)
    {
        std::memcpy(reinterpret_cast<uint8_t*>(dynamicVertexBuffer.m_Buffer.m_AllocationInfo.pMappedData) + startingOffset,
                    buffer.GetData(), buffer.GetSizeInBytes());
    }

    void DebugDrawService::InitializeStyle()
    {
        const float gizmoSizeMultiplier = 1.5f;

        Im3d::Context& context = Im3d::GetContext();
        context.m_gizmoHeightPixels *= gizmoSizeMultiplier;
        context.m_gizmoSizePixels *= gizmoSizeMultiplier;
    }
}  // namespace gce