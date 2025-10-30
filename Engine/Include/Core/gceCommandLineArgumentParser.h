#pragma once

#include "Core/gceServiceConfiguration.h"

namespace gce
{
    class CommandLineArgumentParser
    {
        public:
            CommandLineArgumentParser();

            void Parse(ServiceConfiguration& configuration) const;
    };
}  // namespace gce