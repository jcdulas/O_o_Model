#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One DesignConstrUnion card: the design constraints of a subcase as the union of several DesignConstr sets.
//
// Record: DesignConstrUnion;constraintSetId;<memberSets: memberSetId>
// The set constraintSetId is selected by SubcaseDesignConstrSelection or GlobalDesignConstrSelection; each
// memberSetId<i> is the constraintSetId of a DesignConstr set (a memberSetId<i> is named by one DesignConstrUnion
// only).
struct DesignConstrUnionCard
{
    base::EntityId constraintSetId = 0;
    std::vector<base::EntityId> sets; // the memberSetId<i>; at least one
};

} // namespace oor::model
