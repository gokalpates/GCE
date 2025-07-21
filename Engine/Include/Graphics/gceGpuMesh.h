#pragma once

#include "Graphics/gceGpuBuffer.h"

namespace gce
{
    class GpuMesh
    {
        public:
            GpuMesh();

            GpuBuffer m_VertexBuffer;
            uint32_t m_VertexCount;
            GpuBuffer m_IndexBuffer;
            uint32_t m_IndexCount;
    };
}  // namespace gce