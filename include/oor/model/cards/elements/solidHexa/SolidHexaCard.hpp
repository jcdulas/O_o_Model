#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One SolidHexa card: a six-sided solid element with eight to twenty grid points.
//
// Record: SolidHexa;id;propId;node1;node2;node3;node4;node5;node6;node7;node8;node9;node10;node11;node12;node13;
//     node14;node15;node16;node17;node18;node19;node20
//
// node1 to node8 are the corners; node9 to node20 are the optional points on the edges. `nodes` always has room for all
// twenty: an edge point that is blank on the card (or zero) is 0, so that the edge a point belongs to is its position.
struct SolidHexaCard
{
    static constexpr std::size_t CORNER_COUNT = 8;
    static constexpr std::size_t NODE_COUNT = 20;

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};

    [[nodiscard]] bool hasEdgeNodes() const noexcept
    {
        for (std::size_t index = CORNER_COUNT; index < NODE_COUNT; ++index)
        {
            if (nodes[index] != 0)
                return true;
        }
        return false;
    }
};

} // namespace oor::model
