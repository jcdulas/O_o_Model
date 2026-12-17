#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One ReductionFixedDofs card: degrees of freedom of the fixed boundary set (b-set) for the generalized dynamic
// reduction and the component mode synthesis. It is the FixedBoundaryDofSet card under another name: either of them, or
// both, may be used, and the degrees of freedom form members of the b-set.
//
// Record: ReductionFixedDofs;<pairs: node;components>
// and, for more than four points, the same pairs on the continuation lines. node<i> is a grid or scalar point,
// components<i> the digits of its components as one number (0 for a scalar point). The card has no ID: it adds to the
// b-set of the model.
struct ReductionFixedDofsCard
{
    std::vector<DofPair> dofs;
};

} // namespace oor::model
