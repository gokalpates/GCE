#pragma once

#include <string>
#include <optional>
#include <vector>

namespace gce
{
    class FileDialogService
    {
        public:
            void Message(const std::string& title, const std::string& text);
            void Notify(const std::string& title, const std::string& text);
            std::optional<std::string> OpenFile(const std::string& title,
                                                const std::string& initialPath,
                                                const std::vector<std::string>& filters = {"All Files", "*"});
            std::optional<std::string> SaveFile(const std::string& title,
                                                const std::string& initialPath,
                                                const std::vector<std::string>& filters = {"All Files", "*"});
            std::optional<std::string> SelectFolder(const std::string& title, const std::string& initialPath);
    };
}  // namespace gce