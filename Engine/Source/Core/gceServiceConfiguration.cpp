#include "Core/gceServiceConfiguration.h"

namespace gce
{
    ServiceConfiguration::ServiceConfiguration()
        : m_ArgumentCount(0),
          m_ArgumentValues(nullptr),
          m_WindowTitle("GCEngine Application"),
          m_WindowWidth(1280),
          m_WindowHeight(720),
          m_ProjectDirectory(std::filesystem::current_path())
    {
    }
}  // namespace gce