#pragma once

#include <vector>

#include "Graphics/gceGpuImage.h"

namespace gce
{
    class NGpuImage
    {
        public:
            NGpuImage() = default;
            NGpuImage(uint32_t size);

            void Resize(uint32_t size);
            uint32_t Size() const;
            void Clear();
            GpuImage& operator[](uint32_t index);
            const GpuImage& operator[](uint32_t index) const;

        private:
            std::vector<GpuImage> m_NImages;
    };
}  // namespace gce