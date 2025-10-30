#pragma once

#include <Core/gceISystem.h>
#include <Core/gceServices.h>

namespace sandbox
{
    class Test : public gce::ISystem
    {
        public:
            Test(gce::Services& services);
            ~Test() override;

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void CreateEntities();
            void TestSerialization();

            gce::ResourceManagerService& m_ResourceManagerService;
            gce::SceneService& m_SceneService;
            gce::GraphicsService& m_GraphicsService;
            gce::InputService& m_InputService;
            gce::AssetImporterService& m_AssetImporterService;
            gce::DialogService& m_DialogService;
            gce::LoggerService& m_LoggerService;
    };
}  // namespace sandbox