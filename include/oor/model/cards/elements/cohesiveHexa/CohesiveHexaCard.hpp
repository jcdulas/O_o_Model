#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One CohesiveHexa card (SOL 400): a linear or quadratic three-dimensional cohesive interface element with eight to
// twenty nodes, used to simulate the onset and growth of a delamination between two bodies.
//
// Record: CohesiveHexa;id;propId;node1;node2;node3;node4;node5;node6;node7;node8;node9;node10;node11;node12;node13;
//     node14;node15;node16;node17;node18;node19;node20
//
// node1 to node4 are the corners of the bottom face and node5 to node8 the corners of the top face; node9 to node12 are
// the points on the edges of the bottom face and node17 to node20 the ones on the edges of the top face, node13 to
// node16 the points halfway between the faces, which only make the element compatible with the twenty-node hexahedron
// (the figure of the format). `nodes` always has room for the twenty, in the order of the card, and a point that is
// blank on the card is 0, so that the position of a point says what it is.
//
// id is a positive integer below 100,000,000, unique among the elements of every kind. propId names a CohesiveProp.
// node1 to node8 are required, the other points optional and every point given is unique (the format asks for distinct
// positive integers of every group). The format is not consistent about the optional points: one rule asks for the
// eight corners alone or for all twenty points, while the element is quadratic with node9-node12 and node17-node20 only
// (node13-node16 are there for the compatibility with the hexahedron), and each optional point is described as optional
// on its own. The card follows the descriptions and the format: it refuses nothing about which optional points are
// given, so a deck that the solver takes is read; whether the element is linear or quadratic is a question for the
// model, not for the card.
struct CohesiveHexaCard
{
    static constexpr std::size_t NODE_COUNT = 20;
    static constexpr std::size_t CORNER_COUNT = 8; // node1 to node8 are required

    base::EntityId id = 0;
    base::EntityId propId = 0;
    std::array<base::EntityId, NODE_COUNT> nodes = {};
};

} // namespace oor::model
