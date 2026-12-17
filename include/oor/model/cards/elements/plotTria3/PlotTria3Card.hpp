#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One PlotTria3 card: a dummy triangle that is only drawn on plots.
//
// Record: PlotTria3;id;node1;node2;node3
//
// reference list and the format says no more. Like its two-noded sibling PlotLine2, the element takes no
// part in any solution: it is a triangle drawn between three different grid points. A card holds one element (no second
// group of fields as the PlotLine2 has).
struct PlotTria3Card
{
    base::EntityId id = 0;
    base::EntityId node1 = 0;
    base::EntityId node2 = 0;
    base::EntityId node3 = 0;
};

} // namespace oor::model
