#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <string>

namespace oor::model
{

// One WettedSurfaceLoad card (SOL 400): the load set that stands for an external fluid-structure service, with the
// wetted surface the service loads.
//
// Record: WettedSurfaceLoad;id;wettedSurfaceId;serviceName
// id is the excitationId of a TransientTableLoad (the TransientTableLoad has to exist and be selected for the generator
// of the solver to build the load, though its values do not matter to the external program). wettedSurfaceId names a
// WettedSurface, and serviceName the service, at most eight characters and kept as written: it is the name of the
// ServiceConnection statement and of the FluidStructureControl of the service. Several WettedSurfaceLoad cards
// may have one serviceName: the surfaces are merged and the id of the first replaces the others, so several cards may
// also share one id.
//
// The card is filed under the id as a set (IdSpace::Group, category Other: it is not a load that a LoadCombination or
// a DynamicLoadCombination selects) and defines excitation IDs (CardTable::definesExcitationIds), as the
// EulerFlowBoundary, UserEnforcedVelocity and OccupantAccelField cards do, so the excitationId of a TransientTableLoad
// that names it resolves.
struct WettedSurfaceLoadCard
{
    base::EntityId id = 0;
    base::EntityId wettedSurfaceId = 0;
    std::string serviceName;
};

} // namespace oor::model
