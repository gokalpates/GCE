#include "Core/gceCommandLineArgumentParser.h"

namespace gce
{
    CommandLineArgumentParser::CommandLineArgumentParser(int argc, char** argv)
        : m_ArgumentCount(argc), m_ArgumentValues(m_ArgumentValues)
    {
    }

    void CommandLineArgumentParser::Parse(ServiceConfiguration& configuration) const
    {
    }
}  // namespace gce