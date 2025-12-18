#include "System/Editor/gceEditorStateInspectorPanel.h"

#include <imgui.h>

namespace gce
{
    EditorStateInspectorPanel::EditorStateInspectorPanel(Services& services) : m_StateService(services.GetStateService())
    {
    }

    void EditorStateInspectorPanel::Initialize()
    {
    }

    void EditorStateInspectorPanel::Update()
    {
        if (ImGui::Begin("State Inspector Panel"))
        {
            std::vector<std::pair<std::string, StateType>> states;
            m_StateService.GetStates(states);

            ImGui::Text("%zu states exist.", states.size());

            ImGuiTableFlags tableFlags = ImGuiTableFlags_Resizable;

            if (ImGui::BeginTable("States", 3, tableFlags))
            {
                ImGui::TableSetupColumn("Key");
                ImGui::TableSetupColumn("Type");
                ImGui::TableSetupColumn("Value");

                ImGui::TableHeadersRow();

                for (size_t i = 0u; i < states.size(); i++)
                {
                    ImGui::TableNextRow();

                    auto& state = states[i];

                    ImGui::TableSetColumnIndex(0);
                    DrawKeyColumn(state);

                    ImGui::TableSetColumnIndex(1);
                    DrawTypeColumn(state);

                    ImGui::TableSetColumnIndex(2);
                    DrawValueColumn(state);
                }

                ImGui::EndTable();
            }

            ImGui::End();
        }
    }

    void EditorStateInspectorPanel::Shutdown()
    {
    }

    void EditorStateInspectorPanel::DrawKeyColumn(const std::pair<std::string, StateType>& state)
    {
        ImGui::Text("%s", state.first.c_str());
    }

    void EditorStateInspectorPanel::DrawTypeColumn(const std::pair<std::string, StateType>& state)
    {
        const char* typeText = nullptr;

        switch (state.second)
        {
            case StateType::Bool:
                typeText = "bool";
                break;
            case StateType::Uint32:
                typeText = "uint32";
                break;
            case StateType::Float32:
                typeText = "float32";
                break;
            default:
                typeText = "unknown";
                break;
        }

        ImGui::Text("%s", typeText);
    }

    void EditorStateInspectorPanel::DrawValueColumn(const std::pair<std::string, StateType>& state)
    {
        ImGui::PushID(state.first.c_str());

        const char* key = state.first.c_str();
        StateType type = state.second;

        if (type == StateType::Bool)
        {
            bool value = m_StateService.TryGet<bool>(key).value();
            if (ImGui::Checkbox("", &value))
            {
                m_StateService.Set<bool>(key, value);
            }
        }
        else if (type == StateType::Uint32)
        {
            uint32_t value = m_StateService.TryGet<uint32_t>(key).value();
            if (ImGui::InputScalar("", ImGuiDataType_U32, &value))
            {
                m_StateService.Set<uint32_t>(key, value);
            }
        }
        else
        {
            float value = m_StateService.TryGet<float>(key).value();
            if (ImGui::InputFloat("", &value))
            {
                m_StateService.Set<float>(key, value);
            }
        }

        ImGui::PopID();
    }
}  // namespace gce