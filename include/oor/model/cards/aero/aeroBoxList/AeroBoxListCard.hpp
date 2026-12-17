#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One AeroBoxList card: a list of aerodynamic boxes (or aerodynamic grid points) that an AeroControlSurface, an
// AeroComponent or an AeroSurfaceSplineBoxList or AeroBeamSplineBoxList names by its id.
//
// Record: AeroBoxList;id;<entries: entry>
// or, with ranges: AeroBoxList;id;entry1;Through;entry2;entry3;Through;entry4
// ... The list is kept as written: single IDs and Through ranges, in order. The items are the IDs of the boxes of an
// aerodynamic panel or body (ReferenceTarget::AeroBox), the numbers of the (x, y) pairs of a Mach box lifting surface
// or the aerodynamic grid points of an AeroNode mesh, which the card cannot tell apart.
struct AeroBoxListCard
{
    base::EntityId id = 0;
    std::vector<IdRun> ids;
};

} // namespace oor::model
