#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One AutoConstrExclusion card: degrees of freedom that the AutoSingularityConstrSelection operation must not
// constrain.
//
// Record: AutoConstrExclusion;<pairs: node;components>
// and, for more than four points, the same pairs on the continuation lines. Gi is a grid or scalar point, components<i>
// the digits of its components as one number (0 for a scalar point). The card has no ID: it applies to the whole model.
struct AutoConstrExclusionCard
{
    std::vector<DofPair> dofs;
};

} // namespace oor::model
