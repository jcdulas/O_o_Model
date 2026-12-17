#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One MultiPointConstrValueByLoad card: the load selectable right hand side Ym of one or two equations of
// non-homogeneous multipoint constraints (the MultiPointConstrWithValue cards). The value of an equation replaces the
// rightHandSide of its MultiPointConstrWithValue.
//
// Record: MultiPointConstrValueByLoad;id;dependentNode1;dependentComponents1;rightHandSide1;dependentNode2;
//     dependentComponents2;rightHandSide2
// An equation is named by its dependent degree of freedom: the point dependentNode<i> and the component
// dependentComponents<i> (one of 1 to 6 for a grid point; blank, 0 or 1 for a scalar point; the card keeps 0 for a
// blank). The second equation is optional: its dependentNode2 is 0 when it is absent (then dependentComponents2 and
// rightHandSide2 are 0 too). The format gives no default to rightHandSide<i>; a blank value is kept as 0.0, as the
// EnforcedMotionConstr it resembles does. id is selected by the LoadCombination Case Control command in the static
// solutions, so it is a load set ID like the id of an EnforcedMotionConstr and the card is in the Load category; the
// MultiPointConstrSelection command selects the MultiPointConstrWithValue.
struct MultiPointConstrValueByLoadCard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 2> points{0, 0};
    std::array<std::int32_t, 2> components{0, 0};
    std::array<double, 2> values{0.0, 0.0};

    [[nodiscard]] bool hasSecondEquation() const noexcept { return points[1] != 0; }
};

} // namespace oor::model
