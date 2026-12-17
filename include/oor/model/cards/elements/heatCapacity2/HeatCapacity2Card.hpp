#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One HeatCapacity2 card: a damper (heat capacity, for heat transfer analysis) between two points, with a
// HeatCapacityProp property.
//
// Record: HeatCapacity2;id;propId;node1;node2
//
// node1 and node2 are grid points or scalar points; 0 (or blank) is a grounded end.
struct HeatCapacity2Card
{
    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    base::EntityId node1 = 0;
    base::EntityId node2 = 0;
};

} // namespace oor::model
