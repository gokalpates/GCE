#include "Core/gceCommandLineArgumentParser.h"

#include <CLI/CLI.hpp>

namespace gce
{
    CommandLineArgumentParser::CommandLineArgumentParser()
    {
    }

    std::optional<int> CommandLineArgumentParser::Parse(ServiceConfiguration& configuration) const
    {
        if (!configuration.m_CoreServiceCommandLineParsing)
        {
            return std::nullopt;
        }

        CLI::App application;

        application.add_option("--title", configuration.m_WindowTitle, "Sets window title");
        application.add_option("--width", configuration.m_WindowWidth, "Sets window width");
        application.add_option("--height", configuration.m_WindowHeight, "Sets window height");
        application.add_option("--path", configuration.m_ProjectDirectory, "Sets project directory");

        try
        {
            application.parse(configuration.m_ArgumentCount, configuration.m_ArgumentValues);
        }
        catch (const CLI::ParseError& error)
        {
            return application.exit(error);
        }

        return std::nullopt;
    }
}  // namespace gce