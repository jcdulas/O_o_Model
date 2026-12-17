#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One SphereShape card (SOL 700): a spherical shape that an EulerInitialRegions region (an InitialConditionRegion of
// type Sphere) or an EulerForceRegion region of type Sphere uses to give initial conditions or an acceleration field to
// the Eulerian elements inside it.
//
// Record: SphereShape;id;centerX;centerY;centerZ;radius
// The centre is the origin when blank. Only this entry of the format is typed here: the shapes of the initial
// conditions are named by the id of the region cards, whose shapeType (Surface, SphereShape, Cylinder, BOX, Elements)
// tells which card holds the shape. Sphere has no other entry of the same name, and no keyword tells it from another
// form.
struct SphereShapeCard
{
    base::EntityId id = 0; // unique among the shapes of an Euler region
    double centerX = 0.0;  // the centre
    double centerY = 0.0;
    double centerZ = 0.0;
    double radius = 0.0; // greater than zero
};

} // namespace oor::model
