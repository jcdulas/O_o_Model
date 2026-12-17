#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <vector>

namespace oor::model
{

// One ContactPairList card: the contact table of a load case, a list of ContactPair contact pairs (SOLs 101, 103 to
// 112, 144 to 146, 200, 400 and 700). The ContactSelection command names it.
//
// Record: ContactPairList;id;<pairs: pairId>
// pairIds4 ... over as many continuation lines as needed. A Through range needs every ContactPair between its ends to
// exist.
struct ContactPairListCard
{
    base::EntityId id = 0;         // id: 0 is the load case 0 (blank counts as 0)
    std::vector<ContactRun> pairs; // the ContactPair IDs, single or in ranges (ascending, no By)
};

} // namespace oor::model
