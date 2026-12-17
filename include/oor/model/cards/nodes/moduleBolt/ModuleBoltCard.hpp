#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <vector>

namespace oor::model
{

// One ModuleBolt card: a rigid bolt between two modules made of multi-point constraints (SOLs 101, 103, 400): each pair
// (topNodes<i>, bottomNode<i>) of grid points on the two sides of the cut is tied to the control grid point controlNode
// in all six degrees of freedom, so that the load or enforced motion of controlNode pretensions the bolt. The rules of
// the BoltConnection apply to it.
//
// Record: ModuleBolt;id;controlNode;controlModuleId;topModuleId;bottomModuleId;<keyed sections>
//   Top;<topNodes: topNode>
//   Bottom;<bottomNodes: bottomNode>
// ID is the element ID of the bolt (required). controlNode is the control grid point (required). controlModuleId,
// topModuleId and bottomModuleId are the modules that hold controlNode, the grid points topNodes<i> and the grid points
// bottomNode<i> (0, the main Bulk Data, when blank); a controlModuleId above zero must be topModuleId or
// bottomModuleId. The lists go on over continuation lines (the format draws the grid points in the fields after the
// keyword and numbers them topNodes1 to topNodes6 and then topNodes8: the card reads every field of a line and writes
// seven after the keyword). As in the BoltConnection the lists have the same number of grid points, one pair after the
// other, and controlNode is not in the bottomList list; with the modules, that is checked only when controlNode and the
// bottom grid points are in the same module. The card belongs in the main Bulk Data.
//
// The modules are plain integers. The grid points are looked up in this model (`Node`) only for the module that is 0,
// the main Bulk Data; the others are plain IDs.
struct ModuleBoltCard
{
    base::EntityId id = 0;                   // the element ID of the bolt
    base::EntityId controlNode = 0;          // the control grid point
    base::EntityId controlModuleId = 0;      // the module of controlNode
    base::EntityId topModuleId = 0;          // the module of the topList grid points
    base::EntityId bottomModuleId = 0;       // the module of the bottomList grid points
    std::vector<base::EntityId> topNodes;    // topNodes1, topNodes2, ...
    std::vector<base::EntityId> bottomNodes; // bottomNode1, bottomNode2, ...

    [[nodiscard]] bool operator==(const ModuleBoltCard&) const noexcept = default;
};

} // namespace oor::model
