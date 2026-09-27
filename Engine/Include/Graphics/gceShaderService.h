#pragma once

#include <vector>

#include "Core/gceLoggerService.h"
#include "Graphics/gceShaderCompileOptions.h"

namespace gce
{
    class ShaderService
    {
        public:
            ShaderService(LoggerService& loggerService);

            void Initialize();
            void Shutdown();

            bool CompileShader(const std::string& source,
                               std::vector<uint32_t>& binary,
                               const ShaderCompileOptions& compileOptions);
            void BeginCompilingSession();
            void EndCompilingSession();
            bool IsCompilingSessionActive() const;

        private:
            bool OptimizeBinary(const std::vector<uint32_t>& binary, std::vector<uint32_t>& optimizedBinary);

            LoggerService& m_LoggerService;

            bool m_IsCompilingSessionActive;
    };
}  // namespace gce