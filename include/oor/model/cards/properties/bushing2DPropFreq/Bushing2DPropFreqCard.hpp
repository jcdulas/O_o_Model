#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>

namespace oor::model
{

// One Bushing2DPropFreq card: the frequency dependent stiffness, damping and mass of the Bushing2DProp with the same
// ID, each term given by the TableDynamic that holds its variation against frequency (SOL 400 and the rotor dynamics).
//
// Record: Bushing2DPropFreq;id;<keyed sections>
//   Stiffness;stiffnessTableId11;stiffnessTableId22;stiffnessTableId12;stiffnessTableId21
//   Damping;dampingTableId11;dampingTableId22;dampingTableId12;dampingTableId21
//   Mass;massTableId11;massTableId22;massTableId12;massTableId21
// The terms of a group are fields 3 to 6 of its line. A term that is blank (stored as 0) is not frequency dependent:
// the nominal value of the Bushing2DProp is used. A group with only blank terms is the same as a group that is
// left out. The ID is the one of the Bushing2DProp that the card extends (that Bushing2DProp must exist), so the card
// has an ID space of its own, like the BushingPropFreq, and visits its ID as a property. The tables are TableDynamic
// entries in the space of the dynamic tables. That the card only works in a model with a rotor definition is a rule of
// the solution.
struct Bushing2DPropFreqCard
{
    static constexpr std::size_t TERM_COUNT = 4;

    base::EntityId id = 0;
    std::array<base::EntityId, TERM_COUNT> stiffnessTableIds =
        {}; // stiffnessTableId11, stiffnessTableId22, stiffnessTableId12, stiffnessTableId21
    std::array<base::EntityId, TERM_COUNT> dampingTableIds =
        {}; // dampingTableId11, dampingTableId22, dampingTableId12, dampingTableId21
    std::array<base::EntityId, TERM_COUNT> massTableIds =
        {}; // massTableId11, massTableId22, massTableId12, massTableId21
};

} // namespace oor::model
