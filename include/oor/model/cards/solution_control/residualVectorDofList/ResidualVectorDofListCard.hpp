#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <vector>

namespace oor::model
{

// One ResidualVectorDofList card: the degrees of freedom components of a list of points where unit loads are applied to
// get the static solutions that the residual vector computation uses.
//
// Record: ResidualVectorDofList;components;<nodes: node>
// or, with ranges: ResidualVectorDofList;components;node1;Through;node2
// The list is kept as written: single points and Through ranges, in order. components holds the digits of the
// components as one number (0 for scalar points). The card has no ID.
struct ResidualVectorDofListCard
{
    std::int32_t components = 0;
    std::vector<IdRun> nodes;
};

} // namespace oor::model
