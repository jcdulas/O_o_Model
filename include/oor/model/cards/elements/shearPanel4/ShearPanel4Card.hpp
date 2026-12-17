#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One ShearPanel4 card: a shear panel element with four corner grid points.
//
// Record: ShearPanel4;id;propId;node1;node2;node3;node4
//
// The grid points are listed in order around the perimeter of the panel.
struct ShearPanel4Card
{
    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    std::array<base::EntityId, 4> nodes = {};
};

} // namespace oor::model
