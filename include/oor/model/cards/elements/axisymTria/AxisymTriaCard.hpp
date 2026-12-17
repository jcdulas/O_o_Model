#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One AxisymTria card: an axisymmetric triangular element with three corners and up to three edge points.
//
// Record: AxisymTria;id;propId;node1;node2;node3;node4;node5;node6;materialAngle;matFrameId
//
// node1 to node3 are the corners and node4 to node6 the optional points on the edges: `nodes` always has room for all
// six, and an edge point that is blank on the card is 0.
struct AxisymTriaCard
{
    static constexpr std::size_t CORNER_COUNT = 3;
    static constexpr std::size_t NODE_COUNT = 6;
    static constexpr base::EntityId NO_MAT_FRAME_ID = -1;

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};
    // materialAngle and matFrameId share field 9; a real is an angle in degrees, an integer a coordinate system ID.
    double thetaInDegrees = 0.0;
    base::EntityId matFrameId = NO_MAT_FRAME_ID; // NO_MAT_FRAME_ID: the material direction is given by materialAngle

    [[nodiscard]] bool usesMaterialSystem() const noexcept { return matFrameId != NO_MAT_FRAME_ID; }
};

} // namespace oor::model
