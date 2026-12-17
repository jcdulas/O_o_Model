#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One CohesivePenta card (SOL 400): a linear or quadratic three-dimensional cohesive interface element with six to
// fifteen nodes (a wedge), used to simulate the onset and growth of a delamination between two bodies.
//
// Record: CohesivePenta;id;propId;node1;node2;node3;node4;node5;node6;node7;node8;node9;node10;node11;node12;node13;
//     node14;node15
//
// node1 to node3 are the corners of the bottom triangle and node4 to node6 the corners of the top triangle; node7 to
// node9 are the points on the edges of the bottom triangle and node13 to node15 the ones on the edges of the top
// triangle, node10 to node12 the points halfway between the faces, which only make the element compatible with the
// fifteen-node pentahedron (the figure of the format). `nodes` always has room for the fifteen, in the order of the
// card, and a point that is blank on the card is 0, so that the position of a point says what it is.
//
// id is a positive integer below 100,000,000, unique among the elements of every kind. propId names a CohesiveProp.
// node1 to node6 are required, the other points optional and every point given is unique (the format asks for distinct
// positive integers of every group). As for the CohesiveHexa, the format is not consistent about the optional points
// (the six corners alone or all fifteen points; quadratic with node7-node9 and node13-node15; each one optional on its
// own), and the card refuses nothing about which of them are given.
struct CohesivePentaCard
{
    static constexpr std::size_t NODE_COUNT = 15;
    static constexpr std::size_t CORNER_COUNT = 6; // node1 to node6 are required

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};
};

} // namespace oor::model
