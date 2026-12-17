#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>

namespace oor::model
{

// One RotationalForceLoad card: a static load from an angular velocity and/or an angular acceleration about an axis.
//
// Record: RotationalForceLoad;id;node;frameId;magnitude;radius1;radius2;radius3;methodName;angularAcceleration;
//     mainBulkFlag;regionId
// The axis passes through grid point node (0 or blank: through the origin of the basic system) in the direction
// (radius1, radius2, radius3) of coordinate system frameId. magnitude is the angular velocity in revolutions per unit
// time, angularAcceleration the angular acceleration in revolutions per unit time squared. A blank magnitude or
// angularAcceleration is 0.0; methodName (1 or 2) is 1 when blank.
//
// regionId is a field of the format (ignored for SOL 700) and read in field 11, the third field of the
// continuation line; it is kept as written and is 0 when blank.
struct RotationalForceLoadCard
{
    base::EntityId id = 0;
    base::EntityId node = 0; // node; 0 for the origin
    base::EntityId frameId = 0;
    double magnitude = 0.0;
    std::array<double, 3> axis{0.0, 0.0, 0.0}; // radius1 to radius3
    std::int32_t methodName = 1;
    double angularAcceleration = 0.0;
    std::int32_t mainBulkFlag = 0;
    base::EntityId regionId = 0;
};

} // namespace oor::model
