#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/sets/DofLists.hpp"

#include <vector>

namespace oor::model
{

// One ModuleStructureSet card: the structural grid points or elements of a module that a FluidStructureInterface with
// structureSetId = -1 couples to the fluid.
//
// Record: ModuleStructureSet;moduleId;<ids: id>
// or, with ranges: ModuleStructureSet;moduleId;id1;Through;id2;...
// moduleId is the module (zero or more; the format gives no default and a blank field is read as 0, the main Bulk Data,
// as everywhere in the multi-module cards). The IDs are kept as written: single IDs and Through ranges, in order, over
// as many lines as it takes. Several ModuleStructureSet cards may name the same or other modules. The card can only be
// used when the deck has modules and belongs in the main Bulk Data; the reader keeps it wherever it stands.
//
// The IDs are structural grid points or elements of module moduleId, and the card does not say which, so they are plain
// IDs: nothing is looked up, whatever the module. moduleId is a module number, a plain integer.
struct ModuleStructureSetCard
{
    base::EntityId moduleId = 0; // the module whose structural points or elements are listed
    std::vector<IdRun> ids;      // id1, id2, ...: IDs and Through ranges

    [[nodiscard]] bool operator==(const ModuleStructureSetCard&) const noexcept = default;
};

} // namespace oor::model
