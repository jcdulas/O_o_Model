#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One ViscousDamper2 card: a viscous damper between two grid points, with a ViscousDamperProp property.
//
// Record: ViscousDamper2;id;propId;node1;node2
//
// node1 and node2 are two different grid points.
struct ViscousDamper2Card
{
    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    base::EntityId node1 = 0;
    base::EntityId node2 = 0;
};

} // namespace oor::model
