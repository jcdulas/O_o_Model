#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One NonStructMassUnion card: a set of non-structural mass that is the sum of other sets.
//
// Record: NonStructMassUnion;id;<memberSets: memberSetId>
// Each memberSetId<i> is the set ID of NonStructMass, NonStructMassList, NonStructMassLumped or NonStructMassLumpedList
// cards; none may be the ID of another NonStructMassUnion. A NonStructMassUnion takes precedence over the cards of the
// same set ID.
struct NonStructMassUnionCard
{
    base::EntityId id = 0;
    std::vector<base::EntityId> sets;
};

} // namespace oor::model
