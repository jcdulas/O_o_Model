#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>

namespace oor::model
{

// One Rod2 card: a rod element between two grid points.
//
// Record: Rod2;id;propId;node1;node2
struct Rod2Card
{
    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, 2> nodes = {};
};

} // namespace oor::model
