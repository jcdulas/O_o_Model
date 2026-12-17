#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a RodProp that a DesignPropRelationLinear or DesignPropRelationEquation drives: area (field 4),
// torsionConstant (5), torsionStressCoefficient (6) and NonStructMass (7).
[[nodiscard]] const DesignableCard& rodPropDesignFields();

} // namespace oor::model
