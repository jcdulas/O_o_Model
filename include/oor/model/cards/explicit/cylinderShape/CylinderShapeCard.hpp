#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One CylinderShape card (SOL 700): a cylindrical shape that an EulerInitialRegions region (an InitialConditionRegion
// of type Cylinder) or an EulerForceRegion region of type Cylinder uses to give initial conditions or an acceleration
// field to the Eulerian elements that lie fully or partly inside it. The name of the card has no final E, the type of
// the regions spells it Cylinder.
//
// Record: CylinderShape;id;centerX1;centerY1;centerZ1;centerX2;centerY2;centerZ2;radius
// The cylinder is the set of points within radius of the axis between the two end points (all the coordinates are
// required). Only this entry of the format is typed here: the region cards choose between the shape cards by
// their shapeType, and CylinderShape has no other entry of the same name.
struct CylinderShapeCard
{
    base::EntityId id = 0; // unique among the shapes of an Euler region
    double centerX1 = 0.0; // the first end of the axis
    double centerY1 = 0.0;
    double centerZ1 = 0.0;
    double centerX2 = 0.0; // the second end of the axis
    double centerY2 = 0.0;
    double centerZ2 = 0.0;
    double radius = 0.0; // the radius, greater than zero
};

} // namespace oor::model
