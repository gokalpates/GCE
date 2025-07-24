#include "Core/gceFileDialogService.h"

#include <portable-file-dialogs.h>

namespace gce
{
    void FileDialogService::Message(const std::string& title, const std::string& text)
    {
        auto message = pfd::message::message(title, text, pfd::choice::ok);
    }

    void FileDialogService::Notify(const std::string& title, const std::string& text)
    {
        auto notification = pfd::notify::notify(title, text);
    }

    std::optional<std::string> FileDialogService::OpenFile(const std::string& title,
                                                           const std::string& initialPath,
                                                           const std::vector<std::string>& filters)
    {
        auto openFileDialog = pfd::open_file::open_file(title, initialPath, filters);

        auto result = openFileDialog.result();
        if (result.empty())
        {
            return std::nullopt;
        }

        return result.front();
    }
}  // namespace gce