#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a SpringDofInline that a DesignElemRelationLinear or DesignElemRelationEquation drives, by name:
// stiffness, structuralDamping and stressCoefficient.
[[nodiscard]] const DesignableCard& springDofInlineDesignFields();

} // namespace oor::model
