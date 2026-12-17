#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a ShellQuad4 that a DesignElemRelationLinear or DesignElemRelationEquation drives, by name: offset and
// the corner thicknesses cornerThickness1, cornerThickness2, cornerThickness3 and cornerThickness4. A corner thickness
// the card leaves blank is -1 here (the property thickness is used); a relation gives it a value.
[[nodiscard]] const DesignableCard& shellQuad4DesignFields();

} // namespace oor::model
