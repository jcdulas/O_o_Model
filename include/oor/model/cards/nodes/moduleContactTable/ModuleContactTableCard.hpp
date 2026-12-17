#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nodes/ModuleIds.hpp"

#include <vector>

namespace oor::model
{

// One ModuleContactTable card: a contact table for bodies that lie in different modules (SOLs 101 and 400): the list of
// contact pairs that the Case Control ContactSelection command activates. The format files it among the node entries;
// it is the multi-module counterpart of the ContactPairList, and the two share the ContactSelection numbers.
//
// Record: ModuleContactTable;id;<pairs: module;contactPairId>
// fields 1, 2, 3 ... : after id the fields alternate module and ID, one pair after the other without regard to the
// lines (the pair module4, contactPairId4 of the drawing is split over the two lines). id may be 0: the table of load
// case 0, so zero is a number here, not a blank. module<i> is the module that defines the pair of contactPairId<i>
// (blank or 0: the main Bulk Data) and contactPairId<i> names a contact pair in it: the format calls it a ContactPair,
// and the format text says the table works through the ModuleContactPair option; both belong to the category of the
// contact pairs. The Through option is not supported and blank fields between the pairs are not allowed. Both a common
// deck are read as module and ID pairs; the first one has an odd number of values after id (its last module has no ID),
// which the card refuses.
struct ModuleContactTableCard
{
    base::EntityId id = 0;       // the number the ContactSelection command names; 0 is allowed
    std::vector<ModuleId> pairs; // (module<i>, contactPairId<i>), at least one
};

} // namespace oor::model
