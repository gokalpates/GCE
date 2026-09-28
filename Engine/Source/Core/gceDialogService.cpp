#include "Core/gceDialogService.h"

#include <SDL3/SDL_messagebox.h>

namespace gce
{
    void DialogService::Message(const std::string& title, const std::string& text)
    {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, title.c_str(), text.c_str(), nullptr);
    }

    void DialogService::Notify(const std::string& title, const std::string& text)
    {
        // Until SDL 3.6.0 is stable.
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, title.c_str(), text.c_str(), nullptr);
    }

    std::optional<std::string> DialogService::OpenFile(const std::string& /*title*/,
                                                       const std::string& /*initialPath*/,
                                                       const std::vector<std::string>& /*filters*/)
    {
        return std::nullopt;
    }

    std::optional<std::string> DialogService::SaveFile(const std::string& /*title*/,
                                                       const std::string& /*initialPath*/,
                                                       const std::vector<std::string>& /*filters*/)
    {
        return std::nullopt;
    }

    std::optional<std::string> DialogService::SelectFolder(const std::string& /*title*/,
                                                           const std::string& /*initialPath*/)
    {
        return std::nullopt;
    }
}  // namespace gce
