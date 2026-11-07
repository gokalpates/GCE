#include "Core/gceDialogService.h"

#include <atomic>
#include <filesystem>
#include <sstream>

#include <SDL3/SDL_dialog.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_messagebox.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_timer.h>

namespace gce
{
    namespace
    {
        struct FileDialogResult
        {
                std::optional<std::string> m_Path;
                std::atomic<bool> m_IsDone = false;
        };

        void SDLCALL FileDialogCallback(void* userdata, const char* const* fileList, int /*filter*/)
        {
            auto* result = static_cast<FileDialogResult*>(userdata);

            if (fileList && fileList[0] && fileList[0][0] != '\0')
            {
                result->m_Path = fileList[0];
            }

            result->m_IsDone.store(true, std::memory_order_release);
        }

        std::string ConvertFilterPattern(const std::string& pattern)
        {
            std::istringstream stream(pattern);
            std::string token;
            std::string converted;

            while (stream >> token)
            {
                if (token == "*" || token == "*.*")
                {
                    return "*";
                }

                if (token.starts_with("*."))
                {
                    token.erase(0, 2);
                }

                if (!converted.empty())
                {
                    converted += ";";
                }
                converted += token;
            }

            return converted.empty() ? "*" : converted;
        }

        std::optional<std::string> ShowFileDialog(SDL_FileDialogType type,
                                                  const std::string& title,
                                                  const std::string& initialPath,
                                                  const std::vector<std::string>& filters)
        {
            std::vector<std::string> patterns;
            std::vector<SDL_DialogFileFilter> sdlFilters;
            patterns.reserve(filters.size() / 2);
            sdlFilters.reserve(filters.size() / 2);
            for (size_t i = 0; i + 1 < filters.size(); i += 2)
            {
                patterns.push_back(ConvertFilterPattern(filters[i + 1]));
                sdlFilters.push_back({filters[i].c_str(), patterns.back().c_str()});
            }

            // Engine paths are generic ('/'), but the Windows shell rejects '/' in the dialog's initial folder.
            const std::string nativeInitialPath = std::filesystem::path(initialPath).make_preferred().string();

            SDL_PropertiesID properties = SDL_CreateProperties();
            SDL_SetStringProperty(properties, SDL_PROP_FILE_DIALOG_TITLE_STRING, title.c_str());
            SDL_SetStringProperty(properties, SDL_PROP_FILE_DIALOG_LOCATION_STRING, nativeInitialPath.c_str());
            if (!sdlFilters.empty())
            {
                SDL_SetPointerProperty(properties, SDL_PROP_FILE_DIALOG_FILTERS_POINTER, sdlFilters.data());
                SDL_SetNumberProperty(properties, SDL_PROP_FILE_DIALOG_NFILTERS_NUMBER, static_cast<Sint64>(sdlFilters.size()));
            }

            FileDialogResult result;
            SDL_ShowFileDialogWithProperties(type, FileDialogCallback, &result, properties);

            while (!result.m_IsDone.load(std::memory_order_acquire))
            {
                SDL_PumpEvents();
                SDL_Delay(10);
            }

            SDL_DestroyProperties(properties);

            return result.m_Path;
        }
    }  // namespace

    void DialogService::Message(const std::string& title, const std::string& text)
    {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, title.c_str(), text.c_str(), nullptr);
    }

    void DialogService::Notify(const std::string& title, const std::string& text)
    {
        // Until SDL 3.6.0 is stable.
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, title.c_str(), text.c_str(), nullptr);
    }

    std::optional<std::string> DialogService::OpenFile(const std::string& title,
                                                       const std::string& initialPath,
                                                       const std::vector<std::string>& filters)
    {
        return ShowFileDialog(SDL_FILEDIALOG_OPENFILE, title, initialPath, filters);
    }

    std::optional<std::string> DialogService::SaveFile(const std::string& title,
                                                       const std::string& initialPath,
                                                       const std::vector<std::string>& filters)
    {
        return ShowFileDialog(SDL_FILEDIALOG_SAVEFILE, title, initialPath, filters);
    }

    std::optional<std::string> DialogService::SelectFolder(const std::string& title, const std::string& initialPath)
    {
        return ShowFileDialog(SDL_FILEDIALOG_OPENFOLDER, title, initialPath, {});
    }
}  // namespace gce
