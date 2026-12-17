#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One GravityLoad card: an acceleration (gravity) load.
//
// Record: GravityLoad;id;frameId;magnitude;directionX;directionY;directionZ;mainBulkFlag
// The acceleration is magnitude times the vector (directionX, directionY, directionZ), given in coordinate system
// frameId (0 = basic). The vector must not be zero. mainBulkFlag tells whether frameId is defined in the main Bulk Data
// (-1) or in the partitioned superelement (0).
struct GravityLoadCard
{
    base::EntityId id = 0;
    base::EntityId frameId = 0;
    double magnitude = 0.0; // magnitude
    std::array<double, 3> direction{0.0, 0.0, 0.0};
    std::int32_t mainBulkFlag = 0;
};

} // namespace oor::model
