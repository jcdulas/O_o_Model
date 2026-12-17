#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One FreeBodySupport card: the reference degrees of freedom of a free body (the r-set), which determine its rigid body
// motion.
//
// Record: FreeBodySupport;<pairs: node;components>
// and, for more than four points, the same pairs on the continuation lines (up to 24 degrees of freedom on a card).
// node<i> is a grid or scalar point, components<i> the digits of its components as one number (0 for a scalar point).
// The card has no ID: it applies to the whole model.
struct FreeBodySupportCard
{
    std::vector<DofPair> dofs;
};

} // namespace oor::model
