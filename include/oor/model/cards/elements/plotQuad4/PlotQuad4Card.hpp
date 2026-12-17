#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One PlotQuad4 card: a dummy quadrilateral that is only drawn on plots.
//
// Record: PlotQuad4;id;node1;node2;node3;node4
//
// format list and the format says no more. Like its two-noded sibling PlotLine2, the element takes no part in any
// solution: it is a quadrilateral drawn through four different grid points, in the order node1 to node4 around its
// edge. A card holds one element.
struct PlotQuad4Card
{
    base::EntityId id = 0;
    base::EntityId node1 = 0;
    base::EntityId node2 = 0;
    base::EntityId node3 = 0;
    base::EntityId node4 = 0;
};

} // namespace oor::model
