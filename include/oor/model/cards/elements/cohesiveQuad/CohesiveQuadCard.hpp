#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One CohesiveQuad card (SOL 400): a linear or quadratic planar cohesive interface element with four to eight nodes,
// used to simulate the onset and growth of a delamination between two bodies in plane strain or plane stress.
//
// Record: CohesiveQuad;id;propId;node1;node2;node3;node4;node5;node6;node7;node8
//
// node1 and node2 are the ends of the bottom line and node3 and node4 the ends of the top line; node5 is the point
// halfway along the bottom line (node1-node5-node2) and node7 the one along the top line (node3-node7-node4), node6 and
// node8 the points on the sides, which only make the element compatible with the eight-node quadrilateral. `nodes`
// always has room for the eight, in the order of the card, and a point that is blank on the card is 0, so that the
// position of a point says what it is. The element lies in the x-y plane of the basic system and may be infinitely
// thin: the two lines may coincide in space. The thickness is the thickness of the CohesiveProp.
//
// id is a positive integer below 100,000,000, unique among the elements of every kind. propId names a CohesiveProp.
// node1 to node4 are required, the other points optional, and every point given is unique (the format asks for distinct
// positive integers). The format says the element is quadratic when node5 and node7 are given; the card does not check
// that they come together.
struct CohesiveQuadCard
{
    static constexpr std::size_t NODE_COUNT = 8;
    static constexpr std::size_t CORNER_COUNT = 4; // node1 to node4 are required

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};
};

} // namespace oor::model
