#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One CrackTip2D card: a two-dimensional crack tip element (a dummy element of the format: the deck needs a
// UserDefined8Attributes entry for it, a rule between cards that is not checked here).
//
// Record: CrackTip2D;id;propId;node1;node2;node3;node4;node5;node6;node7;node8;node9;node10;node11;node12;node13;
//     node14;node15;node16;node17;node18
//
// propId names a CrackTip2DProp. The element has two forms, drawn in the format figure of the element:
//   - the full crack: node1 to node10 are required and node11 to node18 are optional (the quadrilateral form);
//   - the symmetric half crack: node1 to node7 are required, node11 to node14 are optional, and node8 to node10 and
//     node15 to node18 must not be given.
// The card does not say which form it is: node8 to node10 all blank is the half crack, so `nodes` keeps the 18 slots, 0
// where a field is blank, and the position of a slot is its node number.
struct CrackTip2DCard
{
    static constexpr std::size_t NODE_COUNT = 18;

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};

    // True when node8, node9 and node10 are all blank: the symmetric half-crack option.
    [[nodiscard]] bool isHalfCrack() const noexcept { return nodes[7] == 0 && nodes[8] == 0 && nodes[9] == 0; }
};

} // namespace oor::model
