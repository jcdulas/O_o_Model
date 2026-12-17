#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One ModeTracking card: the mode tracking of a design optimization (SOL 200; selected by ModeTracking in Case
// Control).
//
// Record: ModeTracking;id;lowRange;highRange;trackingFilter
// The designed modes are looked for among the modes lowRange to highRange; two modes are the same mode when their mass
// normalised cross orthogonality is greater than trackingFilter. A blank lowRange is 0, a blank highRange is the number
// of eigenvalues extracted (which the card does not know: 0 here, written blank), a blank trackingFilter is 0.9.
struct ModeTrackingCard
{
    base::EntityId id = 0;
    std::int32_t lowRange = 0;   // the lowest mode number of the search range
    std::int32_t highRange = 0;  // the highest one; 0 is blank
    double trackingFilter = 0.9; // the filtering parameter of the cross orthogonality check
};

} // namespace oor::model
