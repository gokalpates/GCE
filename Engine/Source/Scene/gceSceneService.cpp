#include "Scene/gceSceneService.h"

namespace gce
{
    Scene& SceneService::GetActiveScene()
    {
        return m_Scene;
    }
}  // namespace gce