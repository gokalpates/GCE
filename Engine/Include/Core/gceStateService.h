#pragma once

#include <string>
#include <optional>
#include <variant>
#include <vector>
#include <unordered_map>
#include <type_traits>

#include "Core/gceStateType.h"

namespace gce
{
    class StateService
    {
        public:
            void Commit();

            template <typename T>
            void Register(const std::string& key, const T& value)
            {
                static_assert(std::is_same_v<T, bool> || std::is_same_v<T, uint32_t> || std::is_same_v<T, float>,
                              "State service only supports bool, uint32_t, float");

                if (m_ActiveStates.find(key) != m_ActiveStates.end())
                {
                    return;
                }

                m_ActiveStates[key] = value;
            }

            template <typename T>
            void Set(const std::string& key, const T& value)
            {
                static_assert(std::is_same_v<T, bool> || std::is_same_v<T, uint32_t> || std::is_same_v<T, float>,
                              "State service only supports bool, uint32_t, float");

                if (m_ActiveStates.find(key) == m_ActiveStates.end())
                {
                    return;
                }

                m_PendingStates[key] = value;
            }

            template <typename T>
            std::optional<T> TryGet(const std::string& key) const
            {
                static_assert(std::is_same_v<T, bool> || std::is_same_v<T, uint32_t> || std::is_same_v<T, float>,
                              "State service only supports bool, uint32_t, float");

                auto iterator = m_ActiveStates.find(key);
                if (iterator != m_ActiveStates.end())
                {
                    if (auto pointer = std::get_if<T>(&iterator->second))
                    {
                        return *pointer;
                    }
                }
                return std::nullopt;
            }

            void GetStates(std::vector<std::pair<std::string, StateType>>& states) const;

        private:
            using StateVariant = std::variant<bool, uint32_t, float>;

            std::unordered_map<std::string, StateVariant> m_PendingStates;
            std::unordered_map<std::string, StateVariant> m_ActiveStates;
    };
}  // namespace gce