#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace oor::model
{

// One UserDofSetList card: the degrees of freedom components of a list of points in a set that the user names.
//
// Record: UserDofSetList;setName;components;<nodes: node>
// or, with ranges: UserDofSetList;setName;components;node1;Through;node2
// setName is one to four characters (or "ZERO" followed by a set name), kept in upper case. The list is kept as
// written: single points and Through ranges, in order. components holds the digits of the components as one number (0
// for scalar points). The card has no ID.
struct UserDofSetListCard
{
    std::string setName;
    std::int32_t components = 0;
    std::vector<IdRun> nodes;
};

} // namespace oor::model
