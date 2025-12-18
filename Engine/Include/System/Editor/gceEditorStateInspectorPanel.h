#pragma once

#include <optional>
#include <utility>

#include "Core/gceISystem.h"
#include "Core/gceServices.h"
#include "Core/gceStateType.h"

namespace gce
{
    class EditorStateInspectorPanel : public ISystem
    {
        public:
            EditorStateInspectorPanel(Services& services);

            void Initialize() override;
            void Update() override;
            void Shutdown() override;

        private:
            void DrawKeyColumn(const std::pair<std::string, StateType>& state);
            void DrawTypeColumn(const std::pair<std::string, StateType>& state);
            void DrawValueColumn(const std::pair<std::string, StateType>& state);

            StateService& m_StateService;
    };
}  // namespace gce