#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One PointMomentLoad card: a concentrated moment at a grid point.
//
// Record: PointMomentLoad;id;node;frameId;magnitude;directionX;directionY;directionZ
// The moment is magnitude times the vector (directionX, directionY, directionZ), given in coordinate system frameId (0
// = basic).
struct PointMomentLoadCard
{
    base::EntityId id = 0;
    base::EntityId node = 0;
    base::EntityId frameId = 0;
    double magnitude = 0.0;
    std::array<double, 3> direction{0.0, 0.0, 0.0};
};

} // namespace oor::model
