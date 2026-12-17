#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One cylindrical coordinate system defined by three grid points: what a CylindricalFrameByNodes card holds for one
// system.
//
// Record: CylindricalFrameByNodes;frameIdA;node1A;node2A;node3A;frameIdB;node1B;node2B;node3B
//
// A CylindricalFrameByNodes card defines one or two systems (A and B). Each system is a card value of its own: reading
// a card with two systems gives two values, and each is written as a CylindricalFrameByNodes card of its own. node1 is
// the origin, node2 a point on the z-axis and node3 a point in the plane of the azimuthal origin.
struct CylindricalFrameByNodesCard
{
    base::EntityId id = 0;
    std::array<base::EntityId, 3> nodes = {};
};

} // namespace oor::model
