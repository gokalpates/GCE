#pragma once

#include <optional>
#include <filesystem>

namespace gce
{
    template <typename T>
    class Resource
    {
        public:
            Resource() = default;
            template <typename... Args>
            Resource(Args&&... args);
            ~Resource() = default;
            Resource(const Resource&) = default;
            Resource(Resource&&) noexcept = default;
            Resource& operator=(const Resource&) = default;
            Resource& operator=(Resource&&) noexcept = default;

            T& Get();
            const T& Get() const;

            T* operator->();
            const T* operator->() const;

            bool IsInternal() const;
            bool IsExternal() const;

        private:
            T m_Data;
            std::optional<std::filesystem::path> m_Source;
    };

    template <typename T>
    template <typename... Args>
    inline Resource<T>::Resource(Args&&... args) : m_Data(std::forward<Args>(args)...)
    {
    }

    template <typename T>
    inline T& Resource<T>::Get()
    {
        return m_Data;
    }

    template <typename T>
    inline const T& Resource<T>::Get() const
    {
        return m_Data;
    }

    template <typename T>
    inline T* Resource<T>::operator->()
    {
        return &m_Data;
    }

    template <typename T>
    inline const T* Resource<T>::operator->() const
    {
        return &m_Data;
    }

    template <typename T>
    inline bool Resource<T>::IsInternal() const
    {
        return !m_Source.has_value();
    }

    template <typename T>
    inline bool Resource<T>::IsExternal() const
    {
        return m_Source.has_value();
    }
}  // namespace gce