#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One SuperelementSupport card: the fictitious supports of a superelement, the determinate reactions of a free-body
// analysis.
//
// Record: SuperelementSupport;superelementId;node1;components1;node2;components2;node3;components3;<pairs: node;
//     components>
// and, for more than three points, the pairs ID components on the continuation lines, four to a line (field 9 on).
// node<i> is a grid or scalar point, components<i> the digits of its components as one number (0 for a scalar point).
// superelementId is a primary superelement, and the points are exterior points of that superelement (the points of its
// part, when the deck has one). The degrees of freedom form members of the r-set, which no other set shares, and must
// be enough to discard the free body modes. The card is not allowed for part superelements, which use FreeBodySupport.
// The card has no ID of its own.
struct SuperelementSupportCard
{
    base::EntityId superelementId = 0;
    std::vector<DofPair> dofs;

    [[nodiscard]] bool operator==(const SuperelementSupportCard&) const noexcept = default;
};

} // namespace oor::model
