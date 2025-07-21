#include "Core/gceCpuMesh.h"

namespace gce
{
    CpuMesh::CpuMesh() : m_VertexStrideInBytes(0u)
    {
    }

    void CpuMesh::SetVertexStrideInBytes(uint32_t vertexStrideInBytes)
    {
        m_VertexStrideInBytes = vertexStrideInBytes;
    }

    uint32_t CpuMesh::GetVertexStrideInBytes() const
    {
        return m_VertexStrideInBytes;
    }

    uint32_t CpuMesh::GetVertexCount() const
    {
        return static_cast<uint32_t>(m_Vertices.size()) / m_VertexStrideInBytes;
    }

    uint32_t CpuMesh::GetIndexCount() const
    {
        return static_cast<uint32_t>(m_Indices.size());
    }

    void CpuMesh::SetIndices(const std::vector<uint32_t>& indices)
    {
        size_t sizeInBytes = indices.size() * sizeof(uint32_t);

        m_Indices.resize(indices.size());
        std::memcpy(m_Indices.data(), indices.data(), sizeInBytes);
    }

    const std::vector<uint8_t>& CpuMesh::GetVertices() const
    {
        return m_Vertices;
    }

    const std::vector<uint32_t>& CpuMesh::GetIndices() const
    {
        return m_Indices;
    }
}  // namespace gce