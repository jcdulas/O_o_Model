#pragma once

#include "oor/base/ids/EntityId.hpp"
#include "oor/model/cards/properties/NonStructMassFields.hpp"

#include <string>
#include <vector>

namespace oor::model
{

// One NonStructMass card: a set of non-structural mass, given per unit area or length on properties or elements.
//
// Record: NonStructMass;id;type;<pairs: targetId;targetValue>
// type is a property type (ShellProp, CompProp, CompPropGlobal, BarProp, BarShapeProp, BeamProp, BeamShapeProp,
// BeamLumpedAreaProp, RodProp, Rod2InlineSection, CurvedBeamProp, ShearPanelProp, TubeProp, ShellConicalProp,
// CrackTip2DProp) or Element, in upper case. targetValue is the mass per unit area for the shells and shear panels, per
// unit length for the bars, beams, rods and tubes, added to the nonStructMass of the property. The set is selected by
// the Case Control command NonStructMassSelection = id; several cards (of any of the NonStructMass cards) may share the
// id.
struct NonStructMassCard
{
    base::EntityId id = 0;
    std::string type;
    std::vector<NonStructMassPair> pairs;
};

} // namespace oor::model
