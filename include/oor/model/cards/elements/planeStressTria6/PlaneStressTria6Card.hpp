#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One PlaneStressTria6 card: a plane stress triangle with three corners and up to three edge points (a card of another
// implementation: it is not in the format).
//
// Record: PlaneStressTria6;id;propId;node1;node2;node3;node4;node5;node6;materialAngle
//
// node1 to node3 are the corners and node4 to node6 the optional points on the edges: `nodes` always has room for all
// six, and an edge point that is blank on the card is 0.
struct PlaneStressTria6Card
{
    static constexpr std::size_t CORNER_COUNT = 3;
    static constexpr std::size_t NODE_COUNT = 6;

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};
    double thetaInDegrees = 0.0; // material property orientation angle
};

} // namespace oor::model
