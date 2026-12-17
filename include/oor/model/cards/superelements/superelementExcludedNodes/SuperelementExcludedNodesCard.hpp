#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"
#include "oor/model/cards/superelements/SuperelementSupport.hpp"

#include <vector>

namespace oor::model
{

// One SuperelementExcludedNodes card: grid points of a part superelement that are left out of its connection to another
// superelement, or to all the others.
//
// Record: SuperelementExcludedNodes;superelementIdA;superelementIdB;<excludedNodes: excludedNodeId>
// or, with ranges: SuperelementExcludedNodes;superelementIdA;superelementIdB;excludedNodeId1;Through;excludedNodeId2
// are those of that part, which has its own ID space); superelementIdB is another superelement or the word All, which
// is also what a blank superelementIdB means (kept as All, no number). superelementIdA and superelementIdB name parts
// or the residual structure, the card belongs in the main Bulk Data and is a fatal error after a
// [model;SuperelementPart], and it works only when the deck has part superelements. The points are kept as written:
// single points and Through ranges, in order.
struct SuperelementExcludedNodesCard
{
    base::EntityId superelementIdA = 0;
    SuperelementOrAll superelementIdB; // nothing is All
    std::vector<IdRun> grids;

    [[nodiscard]] bool operator==(const SuperelementExcludedNodesCard&) const noexcept = default;
};

} // namespace oor::model
