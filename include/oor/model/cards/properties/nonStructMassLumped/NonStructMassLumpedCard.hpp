#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/NonStructMassFields.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One NonStructMassLumped card: a set of lumped non-structural mass, given as a total on properties or elements.
//
// Record: NonStructMassLumped;id;type;<pairs: targetId;targetValue>
// type is as for NonStructMass. targetValue is a mass, not a mass per unit: it is distributed over the elements of the
// property (or the element) in proportion to their area (shells) or length (bars, beams, rods, tubes), so that the mass
// added is targetValue. Several cards may share the id.
struct NonStructMassLumpedCard
{
    base::EntityId id = 0;
    std::string type;
    std::vector<NonStructMassPair> pairs;
};

} // namespace oor::model
