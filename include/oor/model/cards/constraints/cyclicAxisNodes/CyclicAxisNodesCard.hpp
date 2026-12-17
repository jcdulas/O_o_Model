#pragma once

#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One CyclicAxisNodes card: the grid points that lie on the axis of symmetry of a cyclic symmetry model.
//
// Record: CyclicAxisNodes;<nodes: node>
// The points are kept as written in `grids`: single grid points and "first Through last" ranges, in order. A range
// stands for the points that exist between its ends and may not begin or end a line of the card (the writer sees to it;
// the reader does not mind where the words are). The card has no ID of its own (IdSpace::None). The format does not
// limit a deck to one CyclicAxisNodes.
struct CyclicAxisNodesCard
{
    std::vector<IdRun> grids;

    [[nodiscard]] bool operator==(const CyclicAxisNodesCard&) const noexcept = default;
};

} // namespace oor::model
