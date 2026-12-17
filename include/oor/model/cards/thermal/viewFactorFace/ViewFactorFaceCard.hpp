#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>

namespace oor::model
{

// One ViewFactorFace card: the radiation cavity and the shadowing of a surface element face, for the view factor
// calculation.
//
// Record: ViewFactorFace;id;cavityId;shading;betaSubdivisions;gammaSubdivisions;surfaceOffset
// shading is None, CanShade (the face can shade others), CanBeShaded (it can be shaded) or Both (blank).
// betaSubdivisions and gammaSubdivisions, the subelement mesh sizes, are 1 when blank, surfaceOffset is 0.0. cavityId
// is 0 for a face outside every cavity.
struct ViewFactorFaceCard
{
    base::EntityId id = 0;
    base::EntityId cavityId = 0;
    std::string shading = "Both";
    int betaSubdivisions = 1;
    int gammaSubdivisions = 1;
    double surfaceOffset = 0.0;
};

} // namespace oor::model
