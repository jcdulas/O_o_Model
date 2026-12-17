#pragma once

#include "oor/model/design/DesignableCard.hpp"

namespace oor::model
{

// The fields of a PointMassInertia that a DesignElemRelationLinear or DesignElemRelationEquation drives, by the name
// the format gives them (a DesignElemRelationLinear or DesignElemRelationEquation names a field by fieldName and never
// by position): mass, offset1, offset2, offset3, inertia11, inertia21, inertia22, inertia31, inertia32 and inertia33.
[[nodiscard]] const DesignableCard& pointMassInertiaDesignFields();

} // namespace oor::model
