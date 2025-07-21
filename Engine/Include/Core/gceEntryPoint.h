#pragma once

#include "Core/gceServices.h"
#include "Core/gceApplication.h"
#include "Core/gceException.h"

int main()
{
    gce::Services services;
    services.Initialize();

    std::unique_ptr<gce::Application> application = CreateClientApplication(services);
    application->Run();

    services.Shutdown();

    return 0;
}