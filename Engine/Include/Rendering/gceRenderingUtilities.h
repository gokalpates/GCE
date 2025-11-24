#pragma once

#include <string>

#include "Rendering/gceShadingModel.h"

namespace gce
{
    namespace rendering
    {
        namespace utils
        {
            inline std::string GetShadingModelString(ShadingModel model)
            {
                switch (model)
                {
                    case gce::ShadingModel::UnlitTextured:
                        return "UnlitTextured";
                    case gce::ShadingModel::UnlitColored:
                        return "UnlitColored";
                    case gce::ShadingModel::None:
                    default:
                        return "None";
                }
            }

            inline ShadingModel GetShadingModelFromString(const std::string& string)
            {
                if (string == "UnlitTextured")
                {
                    return ShadingModel::UnlitTextured;
                }
                else if (string == "UnlitColored")
                {
                    return ShadingModel::UnlitColored;
                }
                else
                {
                    return ShadingModel::None;
                }
            }
        }  // namespace utils
    }      // namespace rendering

}  // namespace gce