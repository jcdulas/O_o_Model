#pragma once

#include "oor/base/ids/EntityId.hpp"

namespace oor::model
{

// One CompPropFreqDamping card (SOL 400): the frequency dependent structural damping of the CompProp or CompPropGlobal
// with the same id.
//
// Record: CompPropFreqDamping;id;structuralDamping
//
// The ID is the one of the CompProp or CompPropGlobal it extends (the card has an ID space of its own: one
// CompPropFreqDamping for each laminate). structuralDamping is the TableDynamic that gives the non-dimensional
// structural damping coefficient against frequency; it replaces the structuralDamping of the CompProp or
// CompPropGlobal, 0 when blank (the format
//  says the table must be blank or 0 when that structuralDamping is zero, which is a rule between the two cards).
struct CompPropFreqDampingCard
{
    base::EntityId id = 0;
    base::EntityId structuralDamping = 0; // a TableDynamic, 0 when blank
};

} // namespace oor::model
