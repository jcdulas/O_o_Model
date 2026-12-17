#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a ShearPanelProp that a DesignPropRelationLinear or DesignPropRelationEquation drives: thickness (field
// 4), NonStructMass (5), extensionalFactor1 (6) and extensionalFactor2 (7).
[[nodiscard]] const DesignableCard& shearPanelPropDesignFields();

} // namespace oor::model
