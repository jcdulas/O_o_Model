#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One PointsPressureLoad card: a uniform pressure on the triangle or quadrilateral defined by three or four grid
// points.
//
// Record: PointsPressureLoad;id;pressure;node1;node2;node3;node4
// node4 is blank (0 here) for a triangle. The pressure acts in the direction given by the right-hand rule over the
// points in the order of the card (a negative pressure reverses it).
struct PointsPressureLoadCard
{
    base::EntityId id = 0;
    double pressure = 0.0;
    std::array<base::EntityId, 4> nodes{0, 0, 0, 0}; // node1 to node4; nodes[3] is 0 for a triangle

    [[nodiscard]] bool isTriangle() const noexcept { return nodes[3] == 0; }
};

} // namespace oor::model
