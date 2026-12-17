#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One PointForceLoadAlongLine card: a concentrated force at a grid point whose direction is the line from node1 to
// node2.
//
// Record: PointForceLoadAlongLine;id;node;magnitude;node1;node2
// The force is magnitude times the unit vector from node1 to node2 (the two points may not be coincident).
struct PointForceLoadAlongLineCard
{
    base::EntityId id = 0;
    base::EntityId node = 0; // node
    double magnitude = 0.0;  // magnitude
    base::EntityId node1 = 0;
    base::EntityId node2 = 0;
};

} // namespace oor::model
