#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One FreeBodySupportSet card: the reference degrees of freedom of a free body (the r-set) that the FreeBodySupportSet
// Case Control command selects by id. They are added to those of the FreeBodySupport cards.
//
// Record: FreeBodySupportSet;id;node1;components1;node2;components2;node3;components3;<pairs: node;components>
// id is the set the Case Control command names; it is a constraint set ID (IdSpace::Group). node<i> is a grid or scalar
// point, components<i> the digits of its components as one number (0 for a scalar point). Field 8 is blank, so the
// fourth pair is in field 9, the first of the continuation line (up to 18 degrees of freedom on a card).
struct FreeBodySupportSetCard
{
    base::EntityId id = 0;
    std::vector<DofPair> dofs;
};

} // namespace oor::model
