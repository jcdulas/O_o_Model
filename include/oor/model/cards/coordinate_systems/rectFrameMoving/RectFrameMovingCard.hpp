#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One moving rectangular coordinate system defined by three grid points (SOL 700 only): what a RectFrameMoving card
// holds for one system.
//
// Record: RectFrameMoving;frameIdA;node1A;node2A;node3A;frameIdB;node1B;node2B;node3B
//
// A RectFrameMoving card defines one or two systems. Each system is a card value of its own, as for a RectFrameByNodes:
// reading a card with two systems gives two values, and each is written as a RectFrameMoving card of its own. node1 is
// the origin, node2 a point on the z-axis and node3 a point in the x-z plane. The points must be different from one
// another (and not on a line: a rule of their positions, not of the card) and must be defined in an independent
// coordinate system (a rule of the model). Unlike the RectFrameByNodes, the system moves: its position and orientation
// follow the grid points during the analysis, so the positions of a coordinate system code that reads it describe the
// start only.
//
// The members have the names of `RectFrameByNodesCard` (`cid`, `nodes`), so that the code of the analysis module that
// turns a system defined by three points into a frame reads both with the same template.
struct RectFrameMovingCard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 3> nodes = {};
};

} // namespace oor::model
