#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a BeamShapeProp that a DesignPropRelationLinear drives (by name only: the format says a BeamShapeProp
// supports fieldName and not FID, and does not let a DesignPropRelationEquation name it): dimension1, dimension2, ...
// and nonStructMass, each at a station: dimension2 and dimension2(A) are end A, dimension2(B) the last station of the
// card (X/XB = 1.0), dimension2(1), dimension2(2), ... the stations after end A in the order of the card (the last one
// included).
[[nodiscard]] const DesignableCard& beamShapePropDesignFields();

} // namespace oor::model
