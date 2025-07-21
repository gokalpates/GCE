#pragma once

#include "Rendering/gceIRenderer.h"

namespace gce
{
    class NullRenderer : public IRenderer
    {
        public:
            NullRenderer() = default;
            ~NullRenderer() override = default;

            void Initialize() override;
            void Render() override;
            void Shutdown() override;
    };
}  // namespace gce