#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One BoltConnection card: a rigid bolt made of multi-point constraints between pairs of grid points on the two sides
// of its cut (SOLs 101, 103, 400): each pair (topNodes<i>, bottomNodes<i>) is tied to the control grid point
// controlNode in all six degrees of freedom, so that the load or enforced motion of controlNode pretensions the bolt.
// In 3D contact the bottom grid points are replaced by the top ones on the contact surface. (The BoltConnection of
// another implementation of the format, with no topList and bottomList keyword, is another layout and is not read.)
//
// Record: BoltConnection;id;controlNode;<keyed sections>
//   Top;<topNodes: topNode>
//   Bottom;<bottomNodes: bottomNode>
// The two lists have the same number of grid points, one pair after the other; the lists go on over continuation lines.
struct BoltConnectionCard
{
    base::EntityId id = 0;                   // the ID of the bolt (an element ID in the format)
    base::EntityId controlNode = 0;          // the control grid point (not connected to any element, not in bottomList)
    std::vector<base::EntityId> topNodes;    // topNodes1, topNodes2, ...
    std::vector<base::EntityId> bottomNodes; // bottomNodes1, bottomNodes2, ...
};

} // namespace oor::model
