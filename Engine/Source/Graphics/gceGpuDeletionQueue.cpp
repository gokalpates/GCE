#include "Graphics/gceGpuDeletionQueue.h"

namespace gce
{
    GpuDeletionQueue::GpuDeletionQueue(const std::function<void(GpuBuffer&)>& bufferBindlessRemover,
                                       const std::function<void(GpuBuffer&)>& bufferDeletor,
                                       const std::function<void(GpuImage&)>& imageBindlessRemover,
                                       const std::function<void(GpuImage&)>& imageDeletor)
        : m_DelayAmountInFrames(0u),
          m_IsDelayAmountExplicitlySet(false),
          m_BufferBindlessRemover(bufferBindlessRemover),
          m_BufferDeletor(bufferDeletor),
          m_ImageBindlessRemover(imageBindlessRemover),
          m_ImageDeletor(imageDeletor)
    {
    }

    void GpuDeletionQueue::QueueBufferDeletion(GpuBuffer& gpuBuffer)
    {
        DelayedBuffer delayedBuffer;
        delayedBuffer.m_Buffer = gpuBuffer;
        delayedBuffer.m_FramesRemaining = m_DelayAmountInFrames;
        m_DelayedBuffers.push_back(delayedBuffer);

        gpuBuffer.m_Buffer = nullptr;
        gpuBuffer.m_Allocation = nullptr;
        gpuBuffer.m_AllocationInfo = {};
        gpuBuffer.m_Handle = BindlessHandle::Invalid;
        gpuBuffer.m_BindlessType = BindlessBufferType::None;
    }

    void GpuDeletionQueue::QueueNBufferDeletion(NGpuBuffer& nGpuBuffer)
    {
        for (uint32_t i = 0; i < nGpuBuffer.Size(); i++)
        {
            QueueBufferDeletion(nGpuBuffer[i]);
        }

        nGpuBuffer.Clear();
    }

    void GpuDeletionQueue::QueueImageDeletion(GpuImage& gpuImage)
    {
        DelayedImage delayedImage;
        delayedImage.m_Image = gpuImage;
        delayedImage.m_FramesRemaining = m_DelayAmountInFrames;
        m_DelayedImages.push_back(delayedImage);

        gpuImage.m_Image = nullptr;
        gpuImage.m_FullImageView = nullptr;
        gpuImage.m_Allocation = nullptr;
        gpuImage.m_Handle = BindlessHandle::Invalid;
        gpuImage.m_ImageSize = glm::uvec2(0u);
    }

    void GpuDeletionQueue::QueueNImageDeletion(NGpuImage& nGpuImage)
    {
        for (uint32_t i = 0; i < nGpuImage.Size(); i++)
        {
            QueueImageDeletion(nGpuImage[i]);
        }

        nGpuImage.Clear();
    }

    bool GpuDeletionQueue::IsDeletionDelayAmountExplicitlySet() const
    {
        return m_IsDelayAmountExplicitlySet;
    }

    void GpuDeletionQueue::SetDeletionDelayAmountInFrames(uint32_t delayAmountInFrames)
    {
        m_DelayAmountInFrames = delayAmountInFrames;
        m_IsDelayAmountExplicitlySet = true;
    }

    void GpuDeletionQueue::ExecuteQueuedDeletionOperations()
    {
        for (auto it = m_DelayedBuffers.begin(); it != m_DelayedBuffers.end();)
        {
            auto& delayedBuffer = *it;

            delayedBuffer.m_FramesRemaining -= 1u;
            if (delayedBuffer.m_FramesRemaining < 1u)
            {
                m_BufferBindlessRemover(delayedBuffer.m_Buffer);
                m_BufferDeletor(delayedBuffer.m_Buffer);
                it = m_DelayedBuffers.erase(it);
            }
            else
            {
                ++it;
            }
        }

        for (auto it = m_DelayedImages.begin(); it != m_DelayedImages.end();)
        {
            auto& delayedImage = *it;

            delayedImage.m_FramesRemaining -= 1u;
            if (delayedImage.m_FramesRemaining < 1u)
            {
                m_ImageBindlessRemover(delayedImage.m_Image);
                m_ImageDeletor(delayedImage.m_Image);
                it = m_DelayedImages.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    void GpuDeletionQueue::DeleteImmediately()
    {
        for (auto& delayedBuffer : m_DelayedBuffers)
        {
            m_BufferBindlessRemover(delayedBuffer.m_Buffer);
            m_BufferDeletor(delayedBuffer.m_Buffer);
        }

        m_DelayedBuffers.clear();

        for (auto& delayedImage : m_DelayedImages)
        {
            m_ImageBindlessRemover(delayedImage.m_Image);
            m_ImageDeletor(delayedImage.m_Image);
        }

        m_DelayedImages.clear();
    }
}  // namespace gce