#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace oor::model
{

// routineName (field 3): the name of the user subroutine. The format says ExternalInitialValues is the only one that
// can be used, and a blank routineName is ExternalInitialValues, so the card has one word.
enum class InitialValuesUserRoutineRoutine : std::uint8_t
{
    Exinit
};
inline constexpr std::array<std::string_view, 1> INITIAL_VALUES_ROUTINE_WORDS{"ExternalInitialValues"};

// target (field 5): what the variables the routine computes are applied to. A blank target is Element.
enum class InitialValuesUserRoutineTarget : std::uint8_t
{
    Element, // the initial variables go to Euler elements
    Grid     // the initial variables go to Lagrangian grid points
};
inline constexpr std::array<std::string_view, 2> INITIAL_VALUES_TARGET_WORDS{"Element", "Node"};

// One InitialValuesUserRoutine card (SOL 700): initial values of element or grid point variables that a user written
// subroutine computes. The file management statement ServiceConnection gives the group its name and the library of
// routines. As the TransientInitialCondition, it is selected by the InitialConditionSelection command of Case Control
// (the format mentions a TransientInitialCondition command once, but every other initial condition is selected by
// InitialConditionSelection, and the library files this card with them).
//
// Record: InitialValuesUserRoutine;id;group;routineName;elementSetId;target
// id is the set ID the card is filed under (the format calls it a unique output number: the library lets the cards of a
// set share it, as for every initial condition). group is required and has no default; it is a name of one to eight
// characters (the field of the small format), kept in capitals as the group of a UserEnforcedVelocity is (a deck may
// write it in lower case). elementSetId is the IdList of the elements or of the grid points, as target says (a
// reference to a set). No other field exists: the format draws blank cells after target and the reader refuses a value
// in them.
struct InitialValuesUserRoutineCard
{
    base::EntityId id = 0;
    std::string group;
    InitialValuesUserRoutineRoutine routineName = InitialValuesUserRoutineRoutine::Exinit;
    base::EntityId elementSetId = 0; // an IdList of the elements or grid points
    InitialValuesUserRoutineTarget target = InitialValuesUserRoutineTarget::Element;
};

} // namespace oor::model
