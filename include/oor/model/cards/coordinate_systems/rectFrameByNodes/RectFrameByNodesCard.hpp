#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One rectangular coordinate system defined by three grid points: what a RectFrameByNodes card holds for one system.
//
// Record: RectFrameByNodes;frameIdA;node1A;node2A;node3A;frameIdB;node1B;node2B;node3B
//
// A RectFrameByNodes card defines one or two systems (A and B). Each system is a card value of its own: reading a card
// with two systems gives two values, and each is written as a RectFrameByNodes card of its own. node1 is the origin,
// node2 a point on the z-axis and node3 a point in the x-z plane.
struct RectFrameByNodesCard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 3> nodes = {};
};

} // namespace oor::model
