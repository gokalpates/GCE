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
            Resource(const std::filesystem::path& source);
            ~Resource() = default;
            Resource(const Resource&) = default;
            Resource(Resource&&) noexcept = default;
            Resource& operator=(const Resource&) = default;
            Resource& operator=(Resource&&) noexcept = default;

            T& Get();
            const T& Get() const;
            T& operator*();
            const T& operator*() const;
            T* operator->();
            const T* operator->() const;

            void SetSource(const std::optional<std::filesystem::path>& source);
            const std::optional<std::filesystem::path>& GetSource() const;

            bool IsInternal() const;
            bool IsExternal() const;

        private:
            T m_Data;
            std::optional<std::filesystem::path> m_Source;
    };

    template <typename T>
    inline Resource<T>::Resource(const std::filesystem::path& source) : m_Source(source)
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
    inline T& Resource<T>::operator*()
    {
        return m_Data;
    }

    template <typename T>
    inline const T& Resource<T>::operator*() const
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
    inline void Resource<T>::SetSource(const std::optional<std::filesystem::path>& source)
    {
        m_Source = source;
    }

    template <typename T>
    inline const std::optional<std::filesystem::path>& Resource<T>::GetSource() const
    {
        return m_Source;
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