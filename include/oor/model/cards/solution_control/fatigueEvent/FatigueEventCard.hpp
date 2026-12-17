#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace oor::model
{

// The longest event name: fields 3 to 9 of one line, 56 characters.

// One FatigueEvent card: a loading event of a fatigue analysis, the group of FatigueLoad cards that act at the same
// time (SOL 101 and 103: pseudo-static loads and modal participation factors; SOL 108 and 111: random, sine and static
// loads).
//
// Record: FatigueEvent;id;<fatigueLoads: fatigueLoadId>;<keyed sections>
//   Name;eventName
// The fatigueLoadId<i> fill fields 3 to 9 of the first line and of each continuation line, whose field 2 is blank,
// except that the line that holds entryName has no fatigueLoadId. The event name is optional and has up to 56
// characters (it is cut into pieces of 8 in the small format, and the lexer takes each piece for a field, so a piece
// that starts with a digit would be read as a number by the solver, which the check `compat.fatigue-event-name`
// reports; a blank inside the name ends it, so a blank is refused here). The format lists one set of fields for SOL
// 101, 103, 108 and 111, so there is one layout.
//
// The event number is unique among the FatigueEvent and FatigueSequence cards together: each type is its own table
// (IdSpace::PerCardType, the category FatigueEvent that a FatigueSequence names), and the check
// `compat.fatigue-event-id-repeated` reports a number that both types have. A FatigueSequence of SOL 112 holds a
// subcase number where an event is named, which resolves to nothing: the format says so on the eventOrSequenceId<i>
// field.
struct FatigueEventCard
{
    base::EntityId id = 0;
    std::vector<base::EntityId> fatigueLoadIds; // the FatigueLoad cards of the event, at least one
    std::string entryName;                      // the event name, empty when the card has no entryName line
};

} // namespace oor::model
