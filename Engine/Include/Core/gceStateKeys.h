#pragma once

namespace gce
{
    namespace StateKeys
    {
        namespace Service
        {
            inline constexpr const char* DebugDrawInputEnabled = "services.debugdraw.inputenabled";
        }

        namespace System
        {
            namespace Common
            {
                inline constexpr const char* MousePickingEnabled = "system.mousepicking.enabled";
            }

            namespace Editor
            {

            }
        }  // namespace System

        namespace Renderer
        {
            inline constexpr const char* MousePickingSelected = "renderer.mousepicking.selected";
        }
    }  // namespace StateKeys
}  // namespace gce