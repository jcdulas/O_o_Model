#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <vector>

namespace oor::model
{

// One ContactElemSurface card: a contact body or surface made of elements, named by the surfaceId of a ContactBody or
// ContactBodyWithParams.
//
// Record: ContactElemSurface;id;<elements: element>
// A range may go down; By is 1 for a rising range and -1 for a falling one
// when it is left out (stored resolved in each run).
struct ContactElemSurfaceCard
{
    // unique among ContactElemSurface, ContactBoxRegion, ContactPropertyRegion and ContactMaterialRegion
    base::EntityId id = 0;
    std::vector<ContactRun> elements; // the element IDs, single or in ranges
};

} // namespace oor::model
