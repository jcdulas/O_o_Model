#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <vector>

namespace oor::model
{

// One SlidelineOutput card: the secondary nodes at which a slideline contact analysis writes output.
//
// Record: SlidelineOutput;id;<nodes: node>
// over as many continuation lines as needed, or  SlidelineOutput  ID  All  (no continuation line). ID is the contact
// region of a ContactSlideline (slideline contact) or the contact grid in 3D contact: it is not a reference. A range
// may go down (By is 1 or -1 when left out, stored resolved).
struct SlidelineOutputCard
{
    base::EntityId id = 0;
    bool all = false;              // All: every secondary node of the region
    std::vector<ContactRun> nodes; // empty with All
};

} // namespace oor::model
