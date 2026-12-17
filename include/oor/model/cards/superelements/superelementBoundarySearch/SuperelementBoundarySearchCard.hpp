#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"
#include "oor/model/cards/superelements/SuperelementSupport.hpp"

#include <vector>

namespace oor::model
{

// One SuperelementBoundarySearch card: grid points of a part superelement for the automatic search of the boundary with
// another superelement, or with all the others.
//
// Record: SuperelementBoundarySearch;superelementIdA;superelementIdB;<boundaryNodes: boundaryNodeId>
// or, with ranges: SuperelementBoundarySearch;superelementIdA;superelementIdB;boundaryNodeId1;Through;boundaryNodeId2
// superelementIdA is the partitioned superelement whose points the list names (the points are those of that part, which
// has its own ID space); superelementIdB is another superelement or the word All, which is also what a blank
// superelementIdB means (it is kept as All, no number). The points are kept as written: single points and Through
// ranges, in order. The card belongs in the main Bulk Data and is a fatal error for a superelement whose
// EigenMethodSelection is MANUAL.
struct SuperelementBoundarySearchCard
{
    base::EntityId superelementIdA = 0;
    SuperelementOrAll superelementIdB; // nothing is All
    std::vector<IdRun> grids;

    [[nodiscard]] bool operator==(const SuperelementBoundarySearchCard&) const noexcept = default;
};

} // namespace oor::model
