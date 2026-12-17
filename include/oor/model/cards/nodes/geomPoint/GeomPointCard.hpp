#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/base/math/Vec3.hpp"

namespace oor::model
{

// One GeomPoint card: a geometric point that is not a grid point (an edge point for SuperelementLocation, a profile
// point of a BeamArbitrarySectionProp).
//
// Record: GeomPoint;id;positionFrameId;position1;position2;position3
//
// The ID shares the node ID space with the Node cards (the format: unique with respect to the Node IDs).
struct GeomPointCard
{
    base::EntityId id = 0;
    base::EntityId positionFrameId = 0; // coordinate system of the location (0 = basic)
    base::Vec3 xyz;                     // position1 position2 position3 in the system positionFrameId
};

} // namespace oor::model
