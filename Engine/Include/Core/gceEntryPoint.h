#pragma once

#include "Core/gceServiceConfiguration.h"
#include "Core/gceCommandLineArgumentParser.h"
#include "Core/gceServices.h"
#include "Core/gceApplication.h"

int main(int argc, char** argv)
{
    gce::ServiceConfiguration configuration;
    configuration.m_ArgumentCount = argc;
    configuration.m_ArgumentValues = argv;

    ConfigureCoreServices(configuration);

    gce::CommandLineArgumentParser cliArgumentParser;
    if (auto error = cliArgumentParser.Parse(configuration))
    {
        return error.value();
    }

    gce::Services services(configuration);
    services.Initialize();

    {
        std::unique_ptr<gce::Application> application = CreateClientApplication(services);
        application->Run();
    }

    services.Shutdown();

    return 0;
}