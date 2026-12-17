#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One IsoMatExplicitExt card: the additional properties of an IsoMat for solid elements (SOL 700): the equation of
// state.
//
// Record: IsoMatExplicitExt;id;equationOfStateId
// id is the IsoMat that the card extends and equationOfStateId the ID of an equation of state card (equation of state:
// the category EquationOfState). An IsoMatExplicitExt is always needed for solid elements when an ElastoPlasticMat is
// used, except when the yieldCriterion option of the ElastoPlasticMat is creepEquivalentStress, ORTHOCR or SOIL.
struct IsoMatExplicitExtCard
{
    base::EntityId id = 0; // the IsoMat that the card extends
    base::EntityId equationOfStateId = 0;
};

} // namespace oor::model
