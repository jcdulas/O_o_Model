#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One PlaneStressTria3 card: a three-node plane stress element (a card of another implementation: it is not in the
// format).
//
// Record: PlaneStressTria3;id;propId;node1;node2;node3;materialAngle;thicknessFlag;thickness1;thickness2;thickness3
struct PlaneStressTria3Card
{
    static constexpr double NO_THICKNESS = -1.0;

    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    std::array<base::EntityId, 3> nodes = {};
    double thetaInDegrees = 0.0;    // material property orientation angle
    std::int32_t thicknessFlag =
        0; // 0: thickness<i> are thicknesses, 1: thickness<i> are fractions of the property thickness
    // thickness1..T3: thicknesses at the corners; NO_THICKNESS where blank (the property thickness is used).
    std::array<double, 3> cornerThickness = {NO_THICKNESS, NO_THICKNESS, NO_THICKNESS};
};

} // namespace oor::model
