#include "Core/gceCommandLineArgumentParser.h"

#include <CLI/CLI.hpp>

namespace gce
{
    CommandLineArgumentParser::CommandLineArgumentParser(int argc, char** argv)
        : m_ArgumentCount(argc), m_ArgumentValues(m_ArgumentValues)
    {
    }

    void CommandLineArgumentParser::Parse(ServiceConfiguration& configuration) const
    {
        CLI::App application;
    }
}  // namespace gce