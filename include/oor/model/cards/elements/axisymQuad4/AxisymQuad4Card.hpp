#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One AxisymQuad4 card: a four-node axisymmetric quadrilateral ring element (a card of another implementation: it is
// not in the format).
//
// Record: AxisymQuad4;id;propId;node1;node2;node3;node4;materialAngle
struct AxisymQuad4Card
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, 4> nodes = {};
    double thetaInDegrees = 0.0; // material property orientation angle
};

} // namespace oor::model
