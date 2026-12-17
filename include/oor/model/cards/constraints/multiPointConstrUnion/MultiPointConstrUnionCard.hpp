#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One MultiPointConstrUnion card: a multipoint constraint set that is the union of other multipoint constraint sets.
//
// Record: MultiPointConstrUnion;id;<memberSets: memberSetId>
// The memberSetId<i> are set IDs of cards of the Constraint category (MultiPointConstr, ...), kept in the order they
// are written in. The MultiPointConstr Case Control command selects id; a MultiPointConstrUnion wins over a
// MultiPointConstr that has the same id.
struct MultiPointConstrUnionCard
{
    base::EntityId id = 0;
    std::vector<base::EntityId> sets;
};

} // namespace oor::model
