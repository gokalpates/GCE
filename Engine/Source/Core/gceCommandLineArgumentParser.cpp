#include "Core/gceCommandLineArgumentParser.h"

#include <CLI/CLI.hpp>

namespace gce
{
    CommandLineArgumentParser::CommandLineArgumentParser()
    {
    }

    void CommandLineArgumentParser::Parse(ServiceConfiguration& configuration) const
    {
        CLI::App application;

        application.add_option("--title", configuration.m_WindowTitle, "sets window title.");
        application.add_option("--width", configuration.m_WindowWidth, "sets window width.");
        application.add_option("--height", configuration.m_WindowHeight, "sets window height.");
        application.add_option("--path", configuration.m_ProjectPath, "sets project path.");

        try
        {
            application.parse(configuration.m_ArgumentCount, configuration.m_ArgumentValues);
        }
        catch (...)
        {
        }
    }
}  // namespace gce