#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <vector>

namespace oor::model
{

// One ContactPropertyRegion card: a 3D contact region made of all the elements that have one of the listed properties;
// the surfaceId of a ContactBody or ContactBodyWithParams names it. Use properties of one kind only (all shell, all
// solid or all beam).
//
// Record: ContactPropertyRegion;id;<properties: propId>
// ... over as many continuation lines as needed. The Through form is the one whose field 3 is Through, and Through may
// appear in fields 3 to 7; the ranges go up and have no By.
struct ContactPropertyRegionCard
{
    // unique among ContactElemSurface, ContactBoxRegion, ContactPropertyRegion and ContactMaterialRegion
    base::EntityId id = 0;
    std::vector<ContactRun> properties; // the property IDs, single or in ranges
};

} // namespace oor::model
