#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactRuns.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One WettedSurface card (SOL 400): a wetted surface of a fluid-structure co-simulation, a list of wetted elements.
//
// Record: WettedSurface;id;wettedTag;<wettedElems: wettedElemId>
// The list goes on over as many continuation lines as it needs, with no end marker, and mixes single IDs and runs, with
// or without By, in any order. A run is kept as written ("a Through b" with a blank increment is 1) and goes upwards;
// its end points are IDs that must exist, because the kind of reference has no "range" form (a WettedElemSide or
// WettedElemNodes number between them need not). A blank field is the padding of a line. The first line holds nothing
// but id and wettedTag, as the layout has it, so a value in fields 3 to 8 is refused.
//
// wettedTag is the name the surface has for the external fluid code through the service interface: required, kept as
// written.
// The id is unique among the WettedSurface cards (IdSpace::PerCardType, category WettedSurface) and a
// WettedSurfaceLoad names it.
struct WettedSurfaceCard
{
    base::EntityId id = 0;
    std::string wettedTag;
    std::vector<ContactRun> runs; // wettedElemIds, wettedElemId2, ...: wetted elements, singly and in Through/BY runs
};

} // namespace oor::model
