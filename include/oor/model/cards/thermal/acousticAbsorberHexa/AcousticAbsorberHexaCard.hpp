#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One AcousticAbsorberHexa card: an acoustic absorber element, a brick of the coupled fluid-structure analysis.
//
// Record: AcousticAbsorberHexa;id;propId;node1;node2;node3;node4;node5;node6;node7;node8;node9;node10;node11;node12;
//     node17;node18;node19;node20
// (the fields are 1 to 14, then 19 to 22: the edge points node13 to node16 do not exist). node1 to node4 go round one
// quadrilateral face, in order, and node5 to node8 are on the opposite face with node5 opposite node1; the edge points
// node9 to node12 (the face of node1 to node4) and node17 to node20 (the face of node5 to node8) are optional, and the
// corners are not. propId is an AcousticAbsorberHexaProp. `nodes` has node1 to node12 and then node17 to node20, 0
// where an edge point is absent.
struct AcousticAbsorberHexaCard
{
    static constexpr std::size_t NODE_COUNT = 16;

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};
};

} // namespace oor::model
