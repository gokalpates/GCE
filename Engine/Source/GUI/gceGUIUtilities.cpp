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
                        string->resize(data->BufTextLen);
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

            void GetDefaultLayout(std::string& defaultLayout)
            {
                defaultLayout = R"([Window][Debug##Default]
Pos=60,60
Size=400,400
Collapsed=0

[Window][Editor Camera]
Pos=0,773
Size=344,192
Collapsed=0
DockId=0x00000007,0

[Window][Hierarchy Panel]
Pos=0,19
Size=344,384
Collapsed=0
DockId=0x00000001,0

[Window][Component Inspector]
Pos=0,405
Size=344,366
Collapsed=0
DockId=0x00000008,0

[Window][Statistics]
Pos=0,967
Size=344,50
Collapsed=0
DockId=0x00000005,0

[Window][WindowOverViewport_11111111]
Pos=0,19
Size=1920,998
Collapsed=0

[Window][##MainMenuBar]
Size=1920,19
Collapsed=0

[Docking][Data]
DockSpace         ID=0xF8498067 Window=0x1BBC0F80 Pos=0,19 Size=1920,998 Split=X
  DockNode        ID=0x00000002 Parent=0xF8498067 SizeRef=344,998 Split=Y Selected=0xB320F12F
    DockNode      ID=0x00000004 Parent=0x00000002 SizeRef=290,946 Split=Y Selected=0xB320F12F
      DockNode    ID=0x00000006 Parent=0x00000004 SizeRef=290,752 Split=Y Selected=0xB320F12F
        DockNode  ID=0x00000001 Parent=0x00000006 SizeRef=344,384 Selected=0xB320F12F
        DockNode  ID=0x00000008 Parent=0x00000006 SizeRef=344,366 Selected=0xA283D444
      DockNode    ID=0x00000007 Parent=0x00000004 SizeRef=290,192 Selected=0xD299A405
    DockNode      ID=0x00000005 Parent=0x00000002 SizeRef=290,50 Selected=0x553E127E
  DockNode        ID=0x00000003 Parent=0xF8498067 SizeRef=1574,998 CentralNode=1

)";
            }
        }  // namespace utils
    }      // namespace gui
}  // namespace gce