#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One IdList card: a list of structural grid points or elements that other cards (spline, FluidStructureInterface,
// AeroComponent, ...) refer to.
//
// Record: IdList;id;<members: memberId>
// or, with ranges: IdList;id;memberId1;Through;memberId2;memberId3;Through;memberId4
// ...
// or: IdList;id;skin
// The list is kept as written: single IDs and Through ranges, in order. With skin the card has no list (the set is the
// skin of the fluid-structure boundary). The format says the IDs are positive; decks of the public data that use the
// supersonic lifting-surface theory list negative ones, which are kept (zero is refused). Several cards may have the
// same id: they are one set.
struct IdListCard
{
    base::EntityId id = 0;
    bool skin = false;
    std::vector<IdRun> ids;
};

} // namespace oor::model
