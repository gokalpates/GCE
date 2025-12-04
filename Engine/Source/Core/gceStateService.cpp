#include "Core/gceStateService.h"

namespace gce
{
    void StateService::Commit()
    {
        for (auto& [key, value] : m_PendingStates)
        {
            m_ActiveStates[key] = value;
        }

        m_PendingStates.clear();
    }

    void StateService::GetKeys(std::vector<std::pair<std::string, StateType>>& keys) const
    {
        keys.clear();
        keys.reserve(m_ActiveStates.size());

        for (const auto& [key, value] : m_ActiveStates)
        {
            // Variant index directly corresponds to StateType enum.
            keys.emplace_back(key, static_cast<StateType>(value.index()));
        }
    }
}  // namespace gce