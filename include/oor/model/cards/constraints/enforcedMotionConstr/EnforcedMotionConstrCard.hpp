#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One EnforcedMotionConstr card: the value of an enforced motion (displacement, velocity or acceleration) of one or two
// grid points.
//
// Record: EnforcedMotionConstr;id;node1;components1;enforcedValue1;node2;components2;enforcedValue2
// The second group is optional: node2 is 0 when it is absent (then components2 and enforcedValue2 are 0 too).
// components<i> holds the digits of the components as one number (123 for "123", 0 for a scalar point);
// enforcedValue<i> is the value of the enforced motion, 0.0 when blank. id is selected by the LoadCombination Case
// Control command (static analysis) or by the excitationId of a dynamic load: it is a load set ID, like the id of a
// PointForceLoad, and the card is in the Load category.
struct EnforcedMotionConstrCard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 2> nodes{0, 0};
    std::array<std::int32_t, 2> components{0, 0};
    std::array<double, 2> enforced{0.0, 0.0};

    [[nodiscard]] bool hasSecondGroup() const noexcept { return nodes[1] != 0; }
};

} // namespace oor::model
