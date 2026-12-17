#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One AxisymTria6InlineMat card: an axisymmetric triangular cross-section ring element with up to six grid points.
//
// Record: AxisymTria6InlineMat;id;matId;node1;node2;node3;node4;node5;node6;materialAngle
//
// The corners are node1, node3 and node5 (the format: the corner and edge points alternate around the perimeter, unlike
// the ShellTria6) and node2, node4 and node6 are the optional points between them. `nodes` always has room for all six,
// in the order of the card, and a point that is blank on the card is 0. The grid points lie in the x-z plane of the
// basic system.
struct AxisymTria6InlineMatCard
{
    static constexpr std::size_t NODE_COUNT = 6;
    // Is the position (0 for node1) one of the three corners, which are required?
    [[nodiscard]] static constexpr bool isCorner(std::size_t position) noexcept { return position % 2 == 0; }

    base::EntityId id = 0;
    base::EntityId matId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};
    double thetaInDegrees = 0.0; // material property orientation angle
};

} // namespace oor::model
