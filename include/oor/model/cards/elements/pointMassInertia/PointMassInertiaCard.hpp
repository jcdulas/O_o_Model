#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One PointMassInertia card: a concentrated mass at a grid point, with its own offset and inertia.
//
// Record: PointMassInertia;id;node;frameId;mass;offset1;offset2;offset3;inertia11;inertia21;inertia22;inertia31;
//     inertia32;inertia33
//
// frameId is a coordinate system ID, 0 for the basic system, or -1: offset1, offset2, offset3 are then the coordinates
// of the center of gravity in the basic system instead of an offset from the grid point. The format gives no default
// for mass and the offsets; a blank one is 0.0.
struct PointMassInertiaCard
{
    static constexpr base::EntityId BASIC_COORDINATES = -1; // frameId = -1

    base::EntityId id = 0;
    base::EntityId node = 0;
    base::EntityId frameId = 0;
    double mass = 0.0;
    std::array<double, 3> offset = {};  // offset1 offset2 offset3
    std::array<double, 6> inertia = {}; // inertia11 inertia21 inertia22 inertia31 inertia32 inertia33
};

} // namespace oor::model
