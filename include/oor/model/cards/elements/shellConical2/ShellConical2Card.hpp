#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One ShellConical2 card: an axisymmetric conical shell element between two rings, with a ShellConicalProp property.
//
// Record: ShellConical2;id;propId;ringIdA;ringIdB
//
// ringIdA and ringIdB are the IDs of two different AxisymConeRing points (the format: an AxisymConeControl entry must
// be present too). AxisymConeRing is not a typed card yet, so they are not references the library resolves or
// renumbers.
struct ShellConical2Card
{
    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    base::EntityId ringIdA = 0;
    base::EntityId ringIdB = 0;
};

} // namespace oor::model
