#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One PointForceLoadNormal card: a concentrated force at a grid point whose direction is the cross product of the
// vector from node1 to node2 with the vector from node3 to node4.
//
// Record: PointForceLoadNormal;id;node;magnitude;node1;node2;node3;node4
// node1 and node2 may not be coincident, nor may node3 and node4.
struct PointForceLoadNormalCard
{
    base::EntityId id = 0;
    base::EntityId node = 0; // node
    double magnitude = 0.0;  // magnitude
    base::EntityId node1 = 0;
    base::EntityId node2 = 0;
    base::EntityId node3 = 0;
    base::EntityId node4 = 0;
};

} // namespace oor::model
