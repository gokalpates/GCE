#pragma once

#include <vector>

#include "Graphics/gceGpuBuffer.h"

namespace gce
{
	class NGpuBuffer
	{
        public:
            NGpuBuffer() = default;
            NGpuBuffer(uint32_t size);

            void Resize(uint32_t size);
            uint32_t Size() const;
            void Clear();
            GpuBuffer& operator[](uint32_t index);
            const GpuBuffer& operator[](uint32_t index) const;
        private:
            std::vector<GpuBuffer> m_NBuffers;
	};
}