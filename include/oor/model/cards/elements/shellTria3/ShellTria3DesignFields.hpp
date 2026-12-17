#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a ShellTria3 that a DesignElemRelationLinear or DesignElemRelationEquation drives, by name: offset and
// the corner thicknesses cornerThickness1, cornerThickness2 and cornerThickness3. A corner thickness the card leaves
// blank is -1 here (the property thickness is used); a relation gives it a value.
[[nodiscard]] const DesignableCard& shellTria3DesignFields();

} // namespace oor::model
