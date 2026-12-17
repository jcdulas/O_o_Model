#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One AutoConstrExclusionList card: the degrees of freedom components of a list of points that the
// AutoSingularityConstrSelection operation must not constrain.
//
// Record: AutoConstrExclusionList;components;<nodes: node>
// or, with ranges: AutoConstrExclusionList;components;node1;Through;node2
// The list is kept as written: single points and Through ranges, in order. components holds the digits of the
// components as one number (0 for scalar points). The card has no ID: it applies to the whole model.
struct AutoConstrExclusionListCard
{
    std::int32_t components = 0;
    std::vector<IdRun> nodes;
};

} // namespace oor::model
