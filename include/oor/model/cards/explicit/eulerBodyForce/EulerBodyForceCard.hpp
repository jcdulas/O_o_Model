#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One EulerBodyForce card (SOL 700): a body force (an acceleration per unit mass) on the Eulerian elements, in the
// direction of a vector, scaled by a number, by a table of time, or by both. An EulerProp or a flow-boundary definition
// does not name it directly: its number is in the space of the body forces, which the EulerBodyForceSet shares
// (category EulerBodyForce).
//
// Record: EulerBodyForce;id;frameId;scaleFactor;tableId;directionX;directionY;directionZ
// frameId is the coordinate system the vector (directionX, directionY, directionZ) is given in (0 or blank: basic).
// tableId is a TableDynamic of time that gives the scale factor. The format asks for a nonzero scaleFactor or a tableId
// (one of the two) and for at least one nonzero component; the card checks both. A blank scaleFactor is the same as 0.0
// (it has no default, and a zero scaleFactor means no force), and so is a blank component.
struct EulerBodyForceCard
{
    base::EntityId id = 0;      // unique among the body forces
    base::EntityId frameId = 0; // a coordinate system, 0 for the basic one
    double scaleFactor = 0.0;   // the scale factor, not negative
    base::EntityId tableId = 0; // a TableDynamic of the scale factor over time, 0 for none
    double directionX = 0.0;    // the components of the direction in the system frameId
    double directionY = 0.0;
    double directionZ = 0.0;
};

} // namespace oor::model
