#pragma once

#include <vector>
#include <functional>

#include "Graphics/gceGpuBuffer.h"
#include "Graphics/gceGpuImage.h"
#include "Graphics/gceNGpuBuffer.h"
#include "Graphics/gceNGpuImage.h"

namespace gce
{
    class GpuDeletionQueue
    {
        public:
            GpuDeletionQueue(const std::function<void(GpuBuffer&)>& bufferBindlessRemover,
                             const std::function<void(GpuBuffer&)>& bufferDeletor,
                             const std::function<void(GpuImage&)>& imageBindlessRemover,
                             const std::function<void(GpuImage&)>& imageDeletor);

            void QueueBufferDeletion(GpuBuffer& gpuBuffer);
            void QueueNBufferDeletion(NGpuBuffer& nGpuBuffer);
            void QueueImageDeletion(GpuImage& gpuImage);
            void QueueNImageDeletion(NGpuImage& nGpuImage);

            bool IsDeletionDelayAmountExplicitlySet() const;
            void SetDeletionDelayAmountInFrames(uint32_t delayAmountInFrames);

            void ExecuteQueuedDeletionOperations();
            void DeleteImmediately();

        private:
            struct DelayedBuffer
            {
                    GpuBuffer m_Buffer;
                    uint32_t m_FramesRemaining;
            };

            struct DelayedImage
            {
                    GpuImage m_Image;
                    uint32_t m_FramesRemaining;
            };

            uint32_t m_DelayAmountInFrames;
            bool m_IsDelayAmountExplicitlySet;

            std::function<void(GpuBuffer&)> m_BufferBindlessRemover;
            std::function<void(GpuBuffer&)> m_BufferDeletor;
            std::function<void(GpuImage&)> m_ImageBindlessRemover;
            std::function<void(GpuImage&)> m_ImageDeletor;

            std::vector<DelayedBuffer> m_DelayedBuffers;
            std::vector<DelayedImage> m_DelayedImages;
    };
}  // namespace gce