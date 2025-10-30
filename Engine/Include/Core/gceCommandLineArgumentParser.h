#pragma once

#include "Core/gceServiceConfiguration.h"

namespace gce
{
    class CommandLineArgumentParser
    {
        public:
            CommandLineArgumentParser(int argc, char** argv);

            void Parse(ServiceConfiguration& configuration) const;
        private:
            int m_ArgumentCount;
            const char* const* m_ArgumentValues;
    };
}  // namespace gce