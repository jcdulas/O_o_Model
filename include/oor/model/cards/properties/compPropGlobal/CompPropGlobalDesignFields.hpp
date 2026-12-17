#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a CompPropGlobal that a DesignPropRelationLinear or DesignPropRelationEquation drives: bottomOffset,
// NonStructMass, bondAllowable, referenceTemperature and structuralDamping, and the thickness and angle of a ply,
// plyThickness1, plyThickness2, ... and plyAngle1, plyAngle2, ..., numbered in the order of the card. By position
// bottomOffset is field 3, NonStructMass 4, bondAllowable 5, referenceTemperature 7, structuralDamping 8, and the plies
// are one to a line (global ply ID, plyMatId, plyThickness, plyAngle, plyStressOutput, structuralDampingFlag) from
// field 12 on the second line, 22 on the third, ...: the thickness of the first ply is field 14, its angle 15, the
// thickness of the second ply 24. A ply designed by its global ply ID (a DesignPropRelationLinear of kind GPLY) is not
// applied.
[[nodiscard]] const DesignableCard& compPropGlobalDesignFields();

} // namespace oor::model
