#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One extra point defined by an ExtraPoint card.
//
// Record: ExtraPoint;<ids: id>
//
// An ExtraPoint card defines many points, so the card is read as one row per point (ExtraPointFormat::readAll): the
// library keeps no list of IDs, every extra point is a member of the node ID space with its own row, found by
// `ReferenceTarget::Node` like a Node. A written model has one ExtraPoint card per point; a Through range is not
// rebuilt.
struct ExtraPointCard
{
    base::EntityId id = 0;
};

} // namespace oor::model
