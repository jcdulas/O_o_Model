#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One RelativeEnforcedMotionConstr card (SOL 400): the value of an enforced relative motion of one or two grid points,
// taken with respect to the position they had at the previous load step. It is the companion of the
// EnforcedMotionConstr, which gives the total motion.
//
// Record: RelativeEnforcedMotionConstr;id;node1;components1;enforcedValue1;node2;components2;enforcedValue2
// The second group is optional: node2 is 0 when it is absent (then components2 and enforcedValue2 are 0 too).
// components<i> holds the digits of the components as one number (123 for "123"; the format says a blank or 0 is the
// same as 1, which matters for a scalar point, and the card keeps the 0 it reads); enforcedValue<i> is the value of the
// enforced motion, 0.0 when blank (the format
//  gives it no default). id is selected by the LoadCombination Case Control command in the static solutions,
// so it is a load set ID like the id of an EnforcedMotionConstr: a RelativeEnforcedMotionConstr and an
// EnforcedMotionConstr may have the same id but not the same degree of freedom.
struct RelativeEnforcedMotionConstrCard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 2> nodes{0, 0};
    std::array<std::int32_t, 2> components{0, 0};
    std::array<double, 2> enforced{0.0, 0.0};

    [[nodiscard]] bool hasSecondGroup() const noexcept { return nodes[1] != 0; }
};

} // namespace oor::model
