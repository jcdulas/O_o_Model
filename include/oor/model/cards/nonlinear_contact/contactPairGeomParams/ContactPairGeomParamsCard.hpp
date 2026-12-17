#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactParameters.hpp"

#include <vector>

namespace oor::model
{

// One ContactPairGeomParams card: the geometric contact parameters of touching bodies (SOLs 101 and 400, and the glued
// contact of the other solutions; SOL 700 has its own list of names, EigenMethodSelection, adaptiveContactSurface,
// SIDE, ... which the card reads too): the search order, glue options, interference fit, initial gap and the numerical
// parameters of the segment-to-segment method, as (name, value) pairs. The format lists the names. A ContactPair names
// the card by its id.
//
// Record: ContactPairGeomParams;id;<parameters: parameterName;parameterValue>
// (the pairs go on in the continuation lines).
struct ContactPairGeomParamsCard
{
    base::EntityId id = 0;                // id
    std::vector<ContactParameter> params; // in the order of the card
};

} // namespace oor::model
