#pragma once

#include <exception>
#include <string>

namespace gce
{
    class Exception : public std::exception
    {
        public:
            Exception(const char* file, int line);
            const char* what() const noexcept override;

        private:
            std::string m_Message;
    };
}  // namespace gce

#define GCE_THROW_EXCEPTION throw gce::Exception(__FILE__, __LINE__)