#pragma once

#include "Core/gceISystem.h"
#include "Core/gceServices.h"

namespace gce
{
    class DefaultResourceLoaderSystem : public ISystem
    {
        public:
            DefaultResourceLoaderSystem(Services& services);
            ~DefaultResourceLoaderSystem() override;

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