#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a SpringProp property that a DesignPropRelationLinear or DesignPropRelationEquation drives: stiffness,
// structuralDamping and stressCoefficient, named stiffness1, structuralDamping1 and stressCoefficient1 for the first
// property of a card and stiffness2, structuralDamping2 and stressCoefficient2 for the second (a SpringProp card with
// two properties is two rows here, so the property named by its id takes either spelling), or by position 3, 4 and 5
// (7, 8 and 9 for the second property).
[[nodiscard]] const DesignableCard& springPropDesignFields();

} // namespace oor::model
