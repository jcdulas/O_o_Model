#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <compare>

namespace oor::analysis
{

// A point of a superelement: the superelement whose ID space it is named in (0 for the residual structure) and its ID
// there. A part ([model;SuperelementPart]) has an ID space of its own; a list superelement (SuperelementInteriorNodes,
// the superelementId of Node) shares the one of the main Bulk Data; an image (REPEAT, MIRROR, SuperelementCopyPoints)
// uses the IDs of its primary under its own number (the solver's GPLS table of an image lists the primary's IDs).
struct SuperelementPoint
{
    base::EntityId seid = 0;
    base::EntityId nid = 0;

    [[nodiscard]] auto operator<=>(const SuperelementPoint&) const noexcept = default;
};

} // namespace oor::analysis
