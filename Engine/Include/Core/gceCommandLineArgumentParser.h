#pragma once

#include <optional>

#include "Core/gceServiceConfiguration.h"

namespace gce
{
    class CommandLineArgumentParser
    {
        public:
            CommandLineArgumentParser();

            std::optional<int> Parse(ServiceConfiguration& configuration) const;
    };
}  // namespace gce