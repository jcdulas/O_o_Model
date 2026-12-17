#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a TubeProp that a DesignPropRelationLinear or DesignPropRelationEquation drives: outerDiameter (field
// 4), thickness (5), NonStructMass (6) and outerDiameter2 (7).
[[nodiscard]] const DesignableCard& tubePropDesignFields();

} // namespace oor::model
