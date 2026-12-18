#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a CompProp that a DesignPropRelationLinear or DesignPropRelationEquation drives: bottomOffset,
// nonStructMass, bondAllowable, referenceTemperature and structuralDamping, and the thickness and angle of a ply,
// plyThickness1, plyThickness2, ... and plyAngle1, plyAngle2, ..., numbered in the order of the card (for a symmetric
// laminate only the plies the card gives exist). By position bottomOffset is field 3, nonStructMass 4, bondAllowable 5,
// referenceTemperature 7, structuralDamping 8, and the plies start at field 12, two to a line with four fields each
// (plyMatId, plyThickness, plyAngle, plyStressOutput): the thickness of the first ply is field 13, its angle 14, the
// thickness of the second ply 17.
[[nodiscard]] const DesignableCard& compPropDesignFields();

} // namespace oor::model
