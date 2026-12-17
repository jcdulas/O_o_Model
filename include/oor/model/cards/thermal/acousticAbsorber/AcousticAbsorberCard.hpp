#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One AcousticAbsorber card: a frequency-dependent acoustic absorber element on the fluid-structure boundary.
//
// Record: AcousticAbsorber;id;propId;node1;node2;node3;node4
// One grid point is a point impedance, two a line impedance, three a triangle and four a quadrilateral face. A blank
// propId is id (format): stored resolved and always written. `nodes` has the grid points, 0 where one is absent
// (node1 is required).
struct AcousticAbsorberCard
{
    static constexpr std::size_t NODE_COUNT = 4;

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};
};

} // namespace oor::model
