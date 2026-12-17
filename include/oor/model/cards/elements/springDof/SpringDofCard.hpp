#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstdint>

namespace oor::model
{

// One SpringDof card: a scalar spring that refers to a SpringProp property.
//
// Record: SpringDof;id;propId;node1;components1;node2;components2
//
// node1 and node2 are grid points or scalar points; 0 (or blank) is a grounded end, a point whose displacement is zero.
// components1 and components2 are the component (1 to 6) at a grid point, and 0 at a scalar point or at ground.
struct SpringDofCard
{
    base::EntityId id = 0;
    base::EntityId propId = 0; // stored resolved: a blank propId is id
    base::EntityId node1 = 0;
    std::int32_t components1 = 0;
    base::EntityId node2 = 0;
    std::int32_t components2 = 0;
};

} // namespace oor::model
