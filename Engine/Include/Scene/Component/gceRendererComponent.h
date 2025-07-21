#pragma once

#include <vector>

#include "Rendering/gceShadingModel.h"

namespace gce
{
    struct RendererComponent
    {
        public:
            RendererComponent() : m_ShadingModels({ShadingModel::UnlitColored})
            {
            }

            RendererComponent(size_t size) : m_ShadingModels(size, ShadingModel::None)
            {
            }

            RendererComponent(const ShadingModel& model) : m_ShadingModels({model})
            {
            }

            std::vector<ShadingModel> m_ShadingModels;
    };
}  // namespace gce