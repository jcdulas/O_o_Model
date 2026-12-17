#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One PlaneStrainQuad8 card: a plane strain quadrilateral with four corners and up to four edge points (a card of
// another implementation: it is not in the format).
//
// Record: PlaneStrainQuad8;id;propId;node1;node2;node3;node4;node5;node6;node7;node8;materialAngle
//
// node1 to node4 are the corners and node5 to node8 the optional points on the edges: `nodes` always has room for all
// eight, and an edge point that is blank on the card is 0.
struct PlaneStrainQuad8Card
{
    static constexpr std::size_t CORNER_COUNT = 4;
    static constexpr std::size_t NODE_COUNT = 8;

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};
    double thetaInDegrees = 0.0; // material property orientation angle
};

} // namespace oor::model
