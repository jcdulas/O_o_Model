#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a ShellProp that a DesignPropRelationLinear or DesignPropRelationEquation drives: thickness, TS/T,
// nonStructMass, fiberDistance1 and fiberDistance2 by name; by position thickness (4), 12I/T**3 (6), TS/T (8),
// nonStructMass (9), fiberDistance1 (12) and fiberDistance2 (13). The name of 12I/T**3 begins with an integer, so the
// format lets it be given by position only.
[[nodiscard]] const DesignableCard& shellPropDesignFields();

} // namespace oor::model
