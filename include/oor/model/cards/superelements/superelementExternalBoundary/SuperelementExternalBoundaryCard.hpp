#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// The points of a SuperelementExternalBoundary and the components of them that connect the external superelement: one
// point and its components, or a Through range that has the same components.
struct SuperelementExternalBoundaryItem
{
    IdRun points;                // one point (first == last) or "first Through last"
    std::int32_t components = 0; // the digits of the components as one number; 0 (blank) or 1 for a scalar point

    [[nodiscard]] bool operator==(const SuperelementExternalBoundaryItem&) const noexcept = default;
};

// One SuperelementExternalBoundary card: the boundary connection of an external superelement.
//
// Record: SuperelementExternalBoundary;<pairs: nodeId;components>
// or, in the pairs:  nodeId6  "Through"  nodeId7  components6   (a Through takes the place of the components of its
// first point, the last point comes in the next nodeId field and the components after it; it may stand in fields 3, 5
// or 7 of the format numbering, never in the last pair of a line: the writer leaves that pair blank) The pairs fill the
// first line and the continuation lines four to a line, and a pair of blank fields may be left for easier editing,
// which the card does not keep. The order of the pairs is the internal order of the grid points of the creation run, so
// the card keeps it as written. SuperelementExternalBoundary is for partitioned Bulk Data sections and is ignored in
// the main Bulk Data: the points are those of the part, which has its own ID space; the external superelement has no
// grid card for them, so the card is what says they exist (the points of a SuperelementExternalBoundary resolve in the
// part).
struct SuperelementExternalBoundaryCard
{
    std::vector<SuperelementExternalBoundaryItem> items;

    [[nodiscard]] bool operator==(const SuperelementExternalBoundaryCard&) const noexcept = default;
};

} // namespace oor::model
