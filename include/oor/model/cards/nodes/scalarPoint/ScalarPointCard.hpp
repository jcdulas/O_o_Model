#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One scalar point defined by a ScalarPoint card.
//
// Record: ScalarPoint;<ids: id>
//
// A ScalarPoint card defines many points, so the card is read as one row per point (ScalarPointFormat::readAll): the
// library keeps no list of IDs, every scalar point is a member of the node ID space with its own row, found by
// `ReferenceTarget::Node` like a Node. A written model has one ScalarPoint card per point; a Through range is not
// rebuilt.
struct ScalarPointCard
{
    base::EntityId id = 0;
};

} // namespace oor::model
