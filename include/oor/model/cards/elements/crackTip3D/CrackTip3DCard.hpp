#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One CrackTip3D card: a three-dimensional crack tip element (a dummy element of the format: the deck needs
// a UserDefined9Attributes entry for it, a rule between cards that is not checked here).
//
// Record: CrackTip3D;id;propId;node1;node2;node3;node4;node5;node6;node7;node8;node9;node10;node11;node12;node13;
//     node14;node15;node16;node17;node18;node19;node20;node21;node22;node23;node24;node25;node26;node27;node28;
//     node29;node30;node31;node32;node33;node34;node35;node36;node37;node38;node39;node40;node41;node42;node43;
//     node44;node45;node46;node47;node48;node49;node50;node51;node52;node53;node54;node55;node56;node57;node58;
//     node59;node60;node61;node62;node63;node64
// node15 to node22, ... node55 to node62) and a last line with node63 and node64. propId names a CrackTip3DProp and is
// positive, like every other property ID (the format gives it a negative range by mistake).
//
// The element is a block of two faces (node1 to node18 and node19 to node36) and a mid-plane (node37 to node46, with
// the surface points node47 to node64); the figures of the format give the numbering. The two forms the format
// describes:
//   - the full crack: node1 to node10 and node19 to node28 are required, the other points are optional, and node37 to
//     node46 are either all given or all blank (a fatal error otherwise);
//   - the symmetric half crack: node1 to node7 and node19 to node25 are required, and these must not be given: node8 to
//     node10, node15 to node18, node26 to node28, node33 to node36, node43 to node46, node51 to node55 and node60 to
//     node64.
// The card does not say which form it is: node8 to node10 all blank is the half crack. `nodes` keeps the 64 slots, 0
// where a field is blank, and the position of a slot is its node number. The midside points of the two faces "should"
// come in pairs: that is advice, not checked.
struct CrackTip3DCard
{
    static constexpr std::size_t NODE_COUNT = 64;

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};

    // True when node8, node9 and node10 are all blank: the symmetric half-crack option.
    [[nodiscard]] bool isHalfCrack() const noexcept { return nodes[7] == 0 && nodes[8] == 0 && nodes[9] == 0; }
};

} // namespace oor::model
