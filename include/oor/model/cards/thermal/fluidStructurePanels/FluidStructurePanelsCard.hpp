#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One FluidStructurePanels card: panels of the structure for the panel participation of a coupled fluid-structure
// analysis.
//
// Record: FluidStructurePanels;<panels: panelName;panelSetId>
// (more pairs may follow on continuation lines). panelName<i> labels the panel in the output; panelSetId<i> is the
// IdList or TypedIdList that lists the grid points, elements or properties of the panel. `names` and `sets` have one
// entry for each panel.
struct FluidStructurePanelsCard
{
    std::vector<std::string> names;
    std::vector<base::EntityId> sets;
};

} // namespace oor::model
