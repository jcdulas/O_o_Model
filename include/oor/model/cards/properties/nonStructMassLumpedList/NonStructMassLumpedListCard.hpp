#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/NonStructMassFields.hpp"

#include <string>

namespace oor::model
{

// One NonStructMassLumpedList card: the alternate form of NonStructMassLumped, one lumped non-structural mass shared by
// a list of properties or elements.
//
// Record: NonStructMassLumpedList;id;type;nonStructMass;<targets: targetId>
// type is as for NonStructMass. nonStructMass is a mass, distributed over all the elements of the list together in
// proportion to their area (shells) or length (bars, beams, rods, tubes): the mass added is nonStructMass. An element
// that appears more than once in the list counts its area or length each time. The IDs are kept as written, as in
// NonStructMassList.
struct NonStructMassLumpedListCard
{
    base::EntityId id = 0;
    std::string type;
    double nonStructMass = 0.0;
    NonStructMassIdList ids;
};

} // namespace oor::model
