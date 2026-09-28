#include "GUI/gceGUIUtilities.h"

namespace gce
{
    namespace gui
    {
        namespace utils
        {
            bool InputText(const char* label, std::string& text, ImGuiInputTextFlags flags)
            {
                auto callback = [](ImGuiInputTextCallbackData* data) -> int
                {
                    if (data->EventFlag == ImGuiInputTextFlags_CallbackResize)
                    {
                        auto* string = static_cast<std::string*>(data->UserData);
                        string->resize(static_cast<size_t>(data->BufTextLen));
                        data->Buf = string->data();
                    }
                    return 0;
                };

                return ImGui::InputText(label, text.data(), text.capacity() + 1, flags | ImGuiInputTextFlags_CallbackResize,
                                        callback, &text);
            }
        }  // namespace utils
    }  // namespace gui
}  // namespace gce