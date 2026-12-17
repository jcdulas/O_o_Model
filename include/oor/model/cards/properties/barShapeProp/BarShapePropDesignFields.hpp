#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a BarShapeProp that a DesignPropRelationLinear drives (the format does not let a
// DesignPropRelationEquation name a BarShapeProp): dimension1, dimension2, ... as many as the section has, and
// NonStructMass. By position dimension1 is field 12, dimension8 field 19, dimension9 field 22 (the continuation lines
// have eight data fields from the second column), and NonStructMass follows the last dimension, so its field depends on
// the section.
[[nodiscard]] const DesignableCard& barShapePropDesignFields();

} // namespace oor::model
