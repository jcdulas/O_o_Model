#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One ReductionFixedDofList card: the degrees of freedom components of a list of points in the fixed boundary set
// (b-set). It is the FixedBoundaryDofSetList card under another name (either may be used, or both).
//
// Record: ReductionFixedDofList;components;<nodes: node>
// or, with ranges: ReductionFixedDofList;components;node1;Through;node2
// The list is kept as written: single points and Through ranges, in order. components holds the digits of the
// components as one number (0 for scalar points). The card has no ID.
struct ReductionFixedDofListCard
{
    std::int32_t components = 0;
    std::vector<IdRun> nodes;
};

} // namespace oor::model
