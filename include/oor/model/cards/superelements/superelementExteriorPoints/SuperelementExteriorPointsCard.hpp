#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One SuperelementExteriorPoints card: the exterior points of a primary superelement.
//
// Record: SuperelementExteriorPoints;superelementId;<nodes: node>
// or, with ranges: SuperelementExteriorPoints;superelementId;node1;Through;node2
// The points are kept as written: single points and Through ranges, in order. A grid or scalar point is exterior to a
// superelement when structural, rigid or plot elements connect it, and a MultiPointConstr does not count: this card
// gives the connectivity the elements do not. The points are those of the downstream superelement or the residual
// structure, that is, of the main Bulk Data; scalar points may be interior to the residual structure (superelementId 0)
// only. The card is for primary superelements: SuperelementCopyPoints is the card of the secondary ones. superelementId
// is the number of the superelement it defines (IdSpace::Group).
struct SuperelementExteriorPointsCard
{
    base::EntityId superelementId = 0;
    std::vector<IdRun> points;

    [[nodiscard]] bool operator==(const SuperelementExteriorPointsCard&) const noexcept = default;
};

} // namespace oor::model
