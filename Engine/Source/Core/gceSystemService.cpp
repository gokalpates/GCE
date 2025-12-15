#include "Core/gceSystemService.h"

namespace gce
{
    SystemService::SystemService()
    {
    }

    void SystemService::AddSystem(const std::string& name, std::unique_ptr<ISystem> system, SystemType type)
    {
    }

    void SystemService::InitializeApplicationSystems()
    {
    }

    void SystemService::UpdateApplicationSystems()
    {
    }

    void SystemService::ShutdownApplicationSystems()
    {
    }

    bool SystemService::HasSceneSystem(const std::string& name)
    {
        return false;
    }

    ISystem* SystemService::GetSceneSystem(const std::string& name)
    {
        return nullptr;
    }

    void SystemService::GetSceneSystemNames(std::vector<std::string>& names)
    {
    }
}  // namespace gce