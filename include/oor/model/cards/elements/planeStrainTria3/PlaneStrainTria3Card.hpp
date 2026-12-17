#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One PlaneStrainTria3 card: a three-node plane strain element (a card of another implementation: it is not in the
// format).
//
// Record: PlaneStrainTria3;id;propId;node1;node2;node3;materialAngle
struct PlaneStrainTria3Card
{
    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    std::array<base::EntityId, 3> nodes = {};
    double thetaInDegrees = 0.0; // material property orientation angle
};

} // namespace oor::model
