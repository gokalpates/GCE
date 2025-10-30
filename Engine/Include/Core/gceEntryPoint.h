#pragma once

#include "Core/gceServiceConfiguration.h"
#include "Core/gceServices.h"
#include "Core/gceApplication.h"
#include "Core/gceException.h"

int main()
{
    gce::ServiceConfiguration configuration;
    
    gce::Services services(configuration);
    services.Initialize();

    std::unique_ptr<gce::Application> application = CreateClientApplication(services);
    application->Run();

    services.Shutdown();

    return 0;
}