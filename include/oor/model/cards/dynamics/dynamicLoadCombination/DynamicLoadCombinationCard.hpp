#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One term of a DynamicLoadCombination card: a dynamic load set and the scaleFactor factor applied to it.
struct DynamicLoadCombinationTerm
{
    double scaleFactor = 0.0; // termScaleFactor<i>
    // loadSetId<i>: the set ID of a FreqResponseLoadRealImag, FreqResponseLoadAmplitudePhase, TransientTableLoad or
    // TransientFormulaLoad card
    base::EntityId loadSetId = 0;

    [[nodiscard]] bool operator==(const DynamicLoadCombinationTerm&) const noexcept = default;
};

// One DynamicLoadCombination card: a dynamic load made of other dynamic load sets, combined linearly.
//
// Record: DynamicLoadCombination;id;scaleFactor;<terms: termScaleFactor;loadSetId>
// The load is scaleFactor times the sum of termScaleFactor<i> times the dynamic load set loadSetId<i>. The pairs follow
// each other from field 3 on, over as many continuation lines as needed. A DynamicLoadCombination cannot refer to its
// own set ID, and its loadSetId<i> are all different.
struct DynamicLoadCombinationCard
{
    base::EntityId id = 0;
    double scaleFactor = 0.0; // scaleFactor, the overall scale factor
    std::vector<DynamicLoadCombinationTerm> terms;
};

} // namespace oor::model
