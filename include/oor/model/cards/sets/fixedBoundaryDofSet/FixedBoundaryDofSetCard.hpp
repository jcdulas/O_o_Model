#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One FixedBoundaryDofSet card: degrees of freedom of the fixed analysis set (b-set).
//
// Record: FixedBoundaryDofSet;<pairs: node;components>
// and, for more than four points, the same pairs on the continuation lines. node<i> is a grid or scalar point,
// components<i> the digits of its components as one number (0 for a scalar point). The card has no ID: it adds to the
// b-set of the model.
struct FixedBoundaryDofSetCard
{
    std::vector<DofPair> dofs;
};

} // namespace oor::model
