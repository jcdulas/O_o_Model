#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactParameters.hpp"

#include <vector>

namespace oor::model
{

// One ContactAutoParams card: the parameters of the automatic contact generation of SOL 400 (Case Control
// ContactSelection=Automatic), as (name, value) pairs. The primary parameters (connectionType, DISTANCE, ESET,
// SEEDESET, SEEDGSET, PROPSET, RIGIDSET) say how the contact bodies and pairs are found, the secondary ones (BEAMCNT,
// BEAMCAP, DIMENS, EDGECNT, functionKind, friction, IGNTHK, INISF, SELFCONT) refine it, and any parameter of
// ContactParams, ContactPairPhysicalParams, ContactPairGeomParams and ContactBodyParams may be given too.
//
// Record: ContactAutoParams;id;<parameters: parameterName;parameterValue>
// (the pairs go on in the continuation lines). id is reserved for future use (0).
struct ContactAutoParamsCard
{
    base::EntityId id = 0;
    std::vector<ContactParameter> params; // in the order of the card
};

} // namespace oor::model
