#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class DefaultResource : public ISystem
    {
        public:
            DefaultResource(Services& services);
            ~DefaultResource() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void LoadDefaultTexture();
            void CreateDefaultMaterial();
            void CreateDefaultMeshes();
            void CreateCubeMesh();

            GraphicsService& m_GraphicsService;
            ResourceManagerService& m_ResourceManagerService;
            PathService& m_PathService;
    };
}  // namespace gce