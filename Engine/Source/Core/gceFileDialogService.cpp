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

    std::optional<std::string> FileDialogService::SaveFile(const std::string& title,
                                                           const std::string& initialPath,
                                                           const std::vector<std::string>& filters)
    {
        auto saveFileDialog = pfd::save_file::save_file(title, initialPath, filters);

        auto result = saveFileDialog.result();
        if (result.empty())
        {
            return std::nullopt;
        }

        return result;
    }

    std::optional<std::string> FileDialogService::SelectFolder(const std::string& title, const std::string& initialPath)
    {
        auto selectFolderDialog = pfd::select_folder::select_folder(title, initialPath);

        auto result = selectFolderDialog.result();
        if (result.empty())
        {
            return std::nullopt;
        }

        return result;
    }
}  // namespace gce