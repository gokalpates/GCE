#pragma once

#include <string>

namespace gce
{
    class FileDialogService
    {
        public:
            void Message(const std::string& title, const std::string& text);
            void Notify(const std::string& title, const std::string& text);
    };
}  // namespace gce