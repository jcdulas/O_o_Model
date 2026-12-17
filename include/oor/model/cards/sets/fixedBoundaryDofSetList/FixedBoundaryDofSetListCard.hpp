#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One FixedBoundaryDofSetList card: the degrees of freedom components of a list of points in the fixed analysis set
// (b-set).
//
// Record: FixedBoundaryDofSetList;components;<nodes: node>
// or, with ranges: FixedBoundaryDofSetList;components;node1;Through;node2
// The list is kept as written: single points and Through ranges, in order. components holds the digits of the
// components as one number (0 for scalar points). The card has no ID.
struct FixedBoundaryDofSetListCard
{
    std::int32_t components = 0;
    std::vector<IdRun> nodes;
};

} // namespace oor::model
