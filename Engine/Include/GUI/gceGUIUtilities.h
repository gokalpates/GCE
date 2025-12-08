#pragma once

#include <string>

#include <imgui.h>

namespace gce
{
    namespace gui
    {
        namespace utils
        {
            bool InputText(const char* label, std::string& text, ImGuiInputTextFlags flags = ImGuiInputTextFlags_None);
        }  // namespace utils
    }      // namespace gui
}  // namespace gce