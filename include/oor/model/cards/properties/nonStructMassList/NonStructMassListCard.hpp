#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/NonStructMassFields.hpp"

#include <string>

namespace oor::model
{

// One NonStructMassList card: the alternate form of NonStructMass, one value of non-structural mass for a list of
// properties or elements.
//
// Record: NonStructMassList;id;type;nonStructMass;<targets: targetId>
// type is as for NonStructMass. nonStructMass is the mass per unit area (shells, shear panels) or per unit length
// (bars, beams, rods, tubes) added to every property or element of the list. All is every property of the family of
// type (CompProp and CompPropGlobal are ShellProp, BarShapeProp is BarProp, BeamShapeProp and BeamLumpedAreaProp are
// BeamProp) or, with type Element, every element. The list is kept as written: single IDs and Through ranges with their
// increment.
struct NonStructMassListCard
{
    base::EntityId id = 0;
    std::string type;
    double nonStructMass = 0.0;
    NonStructMassIdList ids;
};

} // namespace oor::model
