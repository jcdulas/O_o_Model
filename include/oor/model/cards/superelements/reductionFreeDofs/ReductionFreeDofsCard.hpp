#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One ReductionFreeDofs card: degrees of freedom of the free boundary set (c-set) for the generalized dynamic reduction
// and the component mode synthesis. It is the FreeBoundaryDofSet card under another name: either of them, or both, may
// be used, and the degrees of freedom form members of the c-set.
//
// Record: ReductionFreeDofs;<pairs: node;components>
// and, for more than four points, the same pairs on the continuation lines. node<i> is a grid or scalar point,
// components<i> the digits of its components as one number (0 for a scalar point). The card has no ID: it adds to the
// c-set of the model.
struct ReductionFreeDofsCard
{
    std::vector<DofPair> dofs;
};

} // namespace oor::model
