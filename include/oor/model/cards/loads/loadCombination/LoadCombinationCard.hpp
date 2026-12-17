#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One term of a LoadCombination card: a load set and the scale factor applied to it.
struct LoadCombinationTerm
{
    double scale = 0.0;                   // termScaleFactor<i>
    base::EntityId loadCombinationId = 0; // loadSetId<i>: the set ID of cards of the Load category

    [[nodiscard]] bool operator==(const LoadCombinationTerm&) const noexcept = default;
};

// One LoadCombination card: a static load made of other load sets, combined linearly.
//
// Record: LoadCombination;id;scaleFactor;<terms: termScaleFactor;loadSetId>
// The load is scaleFactor times the sum of termScaleFactor<i> times the load set loadSetId<i>. The pairs follow each
// other from field 3 on, over as many continuation lines as needed.
struct LoadCombinationCard
{
    base::EntityId id = 0;
    double scale = 0.0; // scaleFactor, the overall scale factor
    std::vector<LoadCombinationTerm> terms;
};

} // namespace oor::model
