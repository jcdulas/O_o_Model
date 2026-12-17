#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One AxisymTractionLoad card: a surface traction on the side of an axisymmetric element (ShellAxisym, AxisymQuad9,
// AxisymTria, AxisymTria6InlineMat).
//
// Record: AxisymTractionLoad;id;elemId;tractionA;tractionB;nodeA;nodeB;tractionAngle
// The traction varies linearly from tractionA at nodeA to tractionB at nodeB. tractionB defaults to tractionA, so it is
// stored resolved and always written. tractionAngle is the angle in degrees between the traction and the inward normal
// of the side (0.0 when blank).
struct AxisymTractionLoadCard
{
    base::EntityId id = 0;
    base::EntityId elemId = 0;
    double tractionA = 0.0;
    double tractionB = 0.0;
    base::EntityId nodeA = 0;
    base::EntityId nodeB = 0;
    double tractionAngle = 0.0;
};

} // namespace oor::model
