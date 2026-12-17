#pragma once

#include "oor/base/ids/EntityId.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace oor::model
{

// The time unit of the repeat counts of a sequence in a random vibration analysis (the timeUnit field of SOL 108 and
// 111).
enum class FatigueSequenceTimeUnit : std::uint8_t
{
    Secs,
    Mins,
    Hrs,
    Days,
    Wks,
    Mths,
    Yrs
};
inline constexpr std::array<std::string_view, 7> FATIGUE_SEQUENCE_TIME_UNIT_WORDS{
    "TimeInSeconds", "TimeInMinutes", "TimeInHours", "TimeInDays", "TimeInWeeks", "TimeInMonths", "TimeInYears"};

// The longest name of an equivalent unit: fields 4 to 9 of the line, 48 characters.

// An event or a sequence of a sequence and how many times it is repeated (eventOrSequenceId<i> and repeats<i>).
struct FatigueSequenceItem
{
    base::EntityId eventOrSequenceId =
        // a FatigueEvent or another FatigueSequence (in SOL 112 a subcase number, which is not a card)
        0;
    double repeats =
        1.0; // repeats<i>: the repeats (SOL 101, 103, 112) or the duration in timeUnit units (SOL 108, 111)

    [[nodiscard]] bool operator==(const FatigueSequenceItem&) const noexcept = default;
};

// The "units" line: the equivalent unit the life is reported in.
struct FatigueSequenceUnits
{
    double equivalentUnits = 1.0; // the number of equivalent units of one repeat
    std::string name;             // equivalentUnitName, empty when blank (the solver then writes "Repeats")

    [[nodiscard]] bool operator==(const FatigueSequenceUnits&) const noexcept = default;
};

// One FatigueSequence card: the sequence of loading events of a fatigue analysis (pseudo-static, modal, modal transient
// or random vibration), each with the number of times it is repeated, and possibly other sequences.
//
// Record: FatigueSequence;id;eventOutput;combinationMethod;timeUnit;referenceLoadMagnitude;
//     <sequenceItems: eventOrSequenceId;repeats>;<keyed sections>
//   Units;equivalentUnits;equivalentUnitName
// The sequenceItems start in field 2 of the first continuation line, four pairs to a line; the Units line is optional.
// The two formats share the card name and the fields ID and eventOutput; they differ in combinationMethod (the third
// field) against timeUnit and referenceLoadMagnitude (the fourth and fifth), and the card reads both at once: a card
// with a combinationMethod other than 0 together with a timeUnit other than TimeInSeconds or a referenceLoadMagnitude
// other than 1.0 is refused (check), and otherwise the values the card holds are all defaults of the format it is not.
// The pairs of the two formats are the same, and so is the Units line.
//
// The defaults are static (eventOutput 0, combinationMethod 0, timeUnit TimeInSeconds, referenceLoadMagnitude 1.0, a
// blank repeats<i> is 1.0) and stored resolved; the writer leaves them blank. At least one pair is needed. The ID is
// unique among the FatigueSequence and FatigueEvent cards together (each type is its own table, IdSpace::PerCardType,
// the category FatigueEvent, and the check `compat.fatigue-event-id-repeated` reports a clash); an eventOrSequenceId<i>
// names an event or a sequence of that category.
struct FatigueSequenceCard
{
    base::EntityId id = 0;
    int eventOutput = 0; // 1 asks the fatigue output of each event on its own
    int combinationMethod =
        0; // SOL 101, 103, 112: 0 independent, 1 combined full, 2 combined fast (only 0 is supported)
    FatigueSequenceTimeUnit timeUnit = FatigueSequenceTimeUnit::Secs; // SOL 108, 111
    double referenceLoadMagnitude = 1.0; // SOL 108, 111: the magnitude of the FE load of the transfer function
    std::vector<FatigueSequenceItem> items;
    std::optional<FatigueSequenceUnits> units;
};

} // namespace oor::model
