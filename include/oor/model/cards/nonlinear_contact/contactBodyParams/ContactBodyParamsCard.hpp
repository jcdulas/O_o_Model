#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/nonlinear_contact/ContactParameters.hpp"

#include <vector>

namespace oor::model
{

// One ContactBodyParams card: the parameters of a contact body (SOLs 101 and 400): friction, spline smoothing of the
// surface, check of the contact conditions, heat transfer coefficients, as (name, value) pairs. The format
// lists the names. A ContactBodyWithParams, ContactFaceRegion or ContactNodeRegion names the card by its bodyParamsId.
//
// Record: ContactBodyParams;id;<parameters: parameterName;parameterValue>
// (the pairs go on in the continuation lines).
struct ContactBodyParamsCard
{
    base::EntityId id = 0;                // id
    std::vector<ContactParameter> params; // in the order of the card
};

} // namespace oor::model
