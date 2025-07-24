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
        auto notify = pfd::notify::notify(title, text);
    }
}  // namespace gce