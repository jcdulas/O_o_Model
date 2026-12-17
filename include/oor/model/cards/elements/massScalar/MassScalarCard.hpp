#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One MassScalar card: a scalar mass element between two scalar points, with a MassProp property.
//
// Record: MassScalar;id;propId;scalarPoint1;scalarPoint2
//
// scalarPoint1 and scalarPoint2 are scalar points; 0 (or blank) is a grounded end.
struct MassScalarCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    base::EntityId scalarPoint1 = 0;
    base::EntityId scalarPoint2 = 0;
};

} // namespace oor::model
