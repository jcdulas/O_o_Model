#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One SuperelementInteriorNodes card: the interior grid points of a (list) superelement.
//
// Record: SuperelementInteriorNodes;superelementId;<nodes: node>
// or, with ranges: SuperelementInteriorNodes;superelementId;node1;Through;node2
// The points are kept as written: single points and Through ranges, in order. superelementId names a primary
// superelement; the card is the main way of defining one (the other is the superelementId field of the Node). A grid
// point appears once in all the SuperelementInteriorNodes cards of a deck (a check between cards), and the solver does
// not report a point that no card defines, so the references of the list may name nothing: the model leaves them to a
// check (`superelement.superelement-interior-nodes-missing-node`). All the degrees of freedom of the points are
// interior (the o-set) to the superelement. SuperelementInteriorNodes belongs in the main Bulk Data and is ignored
// inside a part: the points are those of the residual structure.
struct SuperelementInteriorNodesCard
{
    base::EntityId superelementId = 0;
    std::vector<IdRun> grids;

    [[nodiscard]] bool operator==(const SuperelementInteriorNodesCard&) const noexcept = default;
};

} // namespace oor::model
