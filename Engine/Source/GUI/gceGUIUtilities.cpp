#include "GUI/gceGUIUtilities.h"

#include <cstdint>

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

                const uint32_t reserveAmountInBytes = 32u;
                if (text.capacity() == 0u)
                {
                    text.reserve(reserveAmountInBytes);
                }

                return ImGui::InputText(label, text.data(), text.capacity(), flags | ImGuiInputTextFlags_CallbackResize,
                                        callback, &text);
            }
        }  // namespace utils
    }      // namespace gui
}  // namespace gce