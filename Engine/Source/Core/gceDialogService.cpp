#include "Core/gceDialogService.h"

namespace gce
{
    void DialogService::Message(const std::string& title, const std::string& text)
    {
    }

    void DialogService::Notify(const std::string& title, const std::string& text)
    {
    }

    std::optional<std::string> DialogService::OpenFile(const std::string& title,
                                                       const std::string& initialPath,
                                                       const std::vector<std::string>& filters)
    {
        return std::nullopt;
    }

    std::optional<std::string> DialogService::SaveFile(const std::string& title,
                                                       const std::string& initialPath,
                                                       const std::vector<std::string>& filters)
    {
        return std::nullopt;
    }

    std::optional<std::string> DialogService::SelectFolder(const std::string& title, const std::string& initialPath)
    {
        return std::nullopt;
    }
}  // namespace gce