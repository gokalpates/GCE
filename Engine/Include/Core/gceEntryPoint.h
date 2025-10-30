#pragma once

#include "Core/gceServiceConfiguration.h"
#include "Core/gceCommandLineArgumentParser.h"
#include "Core/gceServices.h"
#include "Core/gceApplication.h"
#include "Core/gceException.h"

int main(int argc, char** argv)
{
    auto defaultProjectPath = std::filesystem::canonical(std::filesystem::current_path() / "../../../../Sandbox");

    gce::ServiceConfiguration configuration;
    configuration.m_ArgumentCount = argc;
    configuration.m_ArgumentValues = argv;
    configuration.m_ProjectPath = defaultProjectPath;

    gce::CommandLineArgumentParser cliArgumentParser;
    cliArgumentParser.Parse(configuration);

    gce::Services services(configuration);
    services.Initialize();

    std::unique_ptr<gce::Application> application = CreateClientApplication(services);
    application->Run();

    services.Shutdown();

    return 0;
}