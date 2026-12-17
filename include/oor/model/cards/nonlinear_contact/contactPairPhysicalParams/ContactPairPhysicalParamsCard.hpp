#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactParameters.hpp"

#include <vector>

namespace oor::model
{

// One ContactPairPhysicalParams card: the physical contact parameters of touching bodies (SOLs 101 and 400: friction,
// breaking glue, thermal contact; SOL 700 has its own names, FK, EXP, penaltyScaleFactor, TSTART, contactEndTime,
// initialPenetrationAdjustment, HybridDampingRotorOptions, which the card reads too), as (name, value) pairs. The
// format lists the names. A ContactPair names the card by its physicalParamsId.
//
// Record: ContactPairPhysicalParams;id;<parameters: parameterName;parameterValue>
// (the pairs go on in the continuation lines).
struct ContactPairPhysicalParamsCard
{
    base::EntityId id = 0;                // id
    std::vector<ContactParameter> params; // in the order of the card
};

} // namespace oor::model
