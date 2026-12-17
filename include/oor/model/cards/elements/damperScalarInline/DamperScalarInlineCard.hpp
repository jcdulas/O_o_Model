#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One DamperScalarInline card: a scalar damper between two scalar points, with its own damping (no property).
//
// Record: DamperScalarInline;id;damping;scalarPoint1;scalarPoint2;id2;damping2;scalarPoint3;scalarPoint4
//
// scalarPoint1 and scalarPoint2 are scalar points; 0 (or blank) is a grounded end, but not both. A card may carry a
// second element in fields 5 to 8 (the format shows one per card; a deck may have two): each one is a card of its own
// here.
struct DamperScalarInlineCard
{
    base::EntityId id = 0;
    double damping = 0.0; // damping
    base::EntityId scalarPoint1 = 0;
    base::EntityId scalarPoint2 = 0;
};

} // namespace oor::model
