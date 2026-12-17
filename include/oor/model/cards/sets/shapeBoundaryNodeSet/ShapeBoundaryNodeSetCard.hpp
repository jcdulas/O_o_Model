#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One ShapeBoundaryNodeSet card: the grid points on the boundary of a shape optimisation (SOL 200), with the components
// for which the boundary motion is prescribed (they form the s-set).
//
// Record: ShapeBoundaryNodeSet;components;<nodes: node>
// or, with ranges: ShapeBoundaryNodeSet;components;node1;Through;node2
// The list is kept as written: single points and Through ranges, in order. components holds the digits 1 to 6 of the
// components as one number (it is required). The card has no ID.
struct ShapeBoundaryNodeSetCard
{
    std::int32_t components = 0;
    std::vector<IdRun> nodes;
};

} // namespace oor::model
