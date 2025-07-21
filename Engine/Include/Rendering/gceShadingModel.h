#pragma once

namespace gce
{
    enum class ShadingModel
    {
        UnlitTextured,  //< Material with a texture and no lighting.
        UnlitColored,   //< Material with a solid color and no lighting.
        None            //< No material.
    };
}  // namespace gce