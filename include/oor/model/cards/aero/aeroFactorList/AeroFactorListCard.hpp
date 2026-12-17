#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One AeroFactorList card: a list of real numbers that an aerodynamic card names by its id. What the numbers mean
// depends on the card that names the list: the division points of an aerodynamic panel or body (fractions of the span
// or the chord, one more than the number of boxes), the half-widths of a body (AeroBodyProp), the (x, y) pairs of a
// Mach box (AeroMachBoxPanel), the angles, Mach numbers and deflections of a schedule (AeroControlSchedule), the lift
// curve slopes of a strip (AeroStripProp).
//
// Record: AeroFactorList;id;<factors: factor>
// The numbers run from field 2 to the last field used, with no blank between them. At least one is given.
struct AeroFactorListCard
{
    base::EntityId id = 0;
    std::vector<double> values;
};

} // namespace oor::model
