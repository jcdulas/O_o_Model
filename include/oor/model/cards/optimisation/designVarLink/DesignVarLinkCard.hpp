#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/optimisation/DesignTerms.hpp"

#include <vector>

namespace oor::model
{

// One DesignVarLink card: a design variable that is a linear function of other design variables.
//
// Record: DesignVarLink;id;dependentVarId;constant0;multiplier;<terms: independentId;coefficient>
//   dependentVarId = constant0 + multiplier * (coefficients1*independentIds1 + coefficients2*independentIds2 + ...)
//     (the sum of the coefficients<i>*independentIds<i>, times multiplier)
//
// The ID is for reference only. The variables independentIds<i> must be distinct and a variable that is
// dependent here cannot be independent in another DesignVarLink: the second rule is between cards and is the check
// `design.link-cycle`, with the loops.
struct DesignVarLinkCard
{
    base::EntityId id = 0;
    base::EntityId dependent = 0; // dependentVarId: the DesignVar that depends on the others
    double constant0 = 0.0;
    double multiplier = 1.0;
    std::vector<DesignTerm> terms; // the independentIds<i> and coefficients<i>; at least one
};

} // namespace oor::model
