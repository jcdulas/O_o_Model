#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One PlaneStrainQuad4 card: a four-node plane strain element (a card of another implementation: it is not in the
// format).
//
// Record: PlaneStrainQuad4;id;propId;node1;node2;node3;node4;materialAngle
struct PlaneStrainQuad4Card
{
    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    std::array<base::EntityId, 4> nodes = {};
    double thetaInDegrees = 0.0; // material property orientation angle
};

} // namespace oor::model
