#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nodes/ModuleBoundarySupport.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One ModuleBoundaryNodes card: the grid points of a module that the automatic search of the boundary with another
// module, or with all the others, is limited to.
//
// Record: ModuleBoundaryNodes;moduleIdA;otherModule;<nodes: nodeA>
// or, with ranges: ModuleBoundaryNodes;moduleIdA;otherModule;nodesA1;Through;nodesA2
// moduleIdA is the module whose points the list names (zero or more, 0 when blank: the main Bulk Data); otherModule is
// the other module or the word All, which is also what a blank otherModule means (it is kept as All, no number). The
// points are kept as written: single points and Through ranges, in order, on as many lines as it takes. The card
// belongs in the main Bulk Data (not in a [model;ModuleSection] section) and is meaningful only when the deck has
// modules; the reader keeps it wherever it stands. A ModuleBulkOptions with method Manual makes it a fatal error: a
// rule between cards.
//
// The two modules are plain integers. The points are those of module moduleIdA: they are grid points of the main Bulk
// Data, looked up in this model, only when moduleIdA is 0; for another module they are plain IDs.
struct ModuleBoundaryNodesCard
{
    base::EntityId moduleIdA = 0;                        // the module whose points are listed
    ModuleOrAll otherModule = ModuleOrAll::everything(); // the module it is searched against, or All
    std::vector<IdRun> nodes;                            // nodesA1, nodesA2, ...: points and Through ranges

    [[nodiscard]] bool operator==(const ModuleBoundaryNodesCard&) const noexcept = default;
};

} // namespace oor::model
