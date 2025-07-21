#include "Core/gceException.h"

namespace gce
{
    Exception::Exception(const char* file, int line)
    {
        m_Message += file;
        m_Message += " Line: ";
        m_Message += std::to_string(line);
    }

    const char* Exception::what() const noexcept
    {
        return m_Message.c_str();
    }
}  // namespace gce