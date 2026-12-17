#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One ReductionFreeDofList card: the degrees of freedom components of a list of points in the free boundary set
// (c-set). It is the FreeBoundaryDofSetList card under another name (either may be used, or both).
//
// Record: ReductionFreeDofList;components;<nodes: node>
// or, with ranges: ReductionFreeDofList;components;node1;Through;node2
// or: ReductionFreeDofList;All
// The list is kept as written: single points and Through ranges, in order. components holds the digits of the
// components as one number (0 for scalar points). With the word All every a-set degree of freedom is free: `all` is
// set, and the card has no component and no point. The card has no ID.
struct ReductionFreeDofListCard
{
    std::int32_t components = 0;
    std::vector<IdRun> nodes;
    bool all = false;
};

} // namespace oor::model
