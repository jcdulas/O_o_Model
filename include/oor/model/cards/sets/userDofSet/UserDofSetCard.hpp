#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One UserDofSet card: degrees of freedom of a set that the user names.
//
// Record: UserDofSet;setName;node1;components1;node2;components2;node3;components3;<pairs: node;components>
// and, for more than three points, four pairs ID components on each continuation line. setName is one to four
// characters (or "ZERO" followed by a set name: the degrees of freedom are then taken out of that set), kept in upper
// case. node<i> is a grid or scalar point, components<i> the digits of its components as one number (0 for a scalar
// point). The card has no ID.
struct UserDofSetCard
{
    std::string setName;
    std::vector<DofPair> dofs;
};

} // namespace oor::model
