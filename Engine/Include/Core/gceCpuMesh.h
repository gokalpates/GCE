#pragma once

#include <vector>
#include <cstdint>
#include <cstring>

namespace gce
{
    class CpuMesh
    {
        public:
            CpuMesh();

            void SetVertexStrideInBytes(uint32_t vertexStrideInBytes);
            uint32_t GetVertexStrideInBytes() const;

            uint32_t GetVertexCount() const;
            uint32_t GetIndexCount() const;

            template <typename T>
            void SetVertices(const std::vector<T>& vertices)
            {
                size_t sizeInBytes = vertices.size() * sizeof(T);
                m_Vertices.resize(sizeInBytes);

                std::memcpy(m_Vertices.data(), vertices.data(), sizeInBytes);
            }

            void SetIndices(const std::vector<uint32_t>& indices);

            template <typename T>
            T* GetVerticesAs()
            {
                return reinterpret_cast<T*>(m_Vertices.data());
            }

            const std::vector<uint8_t>& GetVertices() const;
            const std::vector<uint32_t>& GetIndices() const;

        private:
            std::vector<uint8_t> m_Vertices;
            uint32_t m_VertexStrideInBytes;

            std::vector<uint32_t> m_Indices;
    };
}  // namespace gce